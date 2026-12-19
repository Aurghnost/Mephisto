#include "mephisto/gpu/vulkan/swapchain.hpp"

using namespace mephisto;

using namespace vulkan;

Swapchain::Swapchain(Context& context, CommandPool& cp, VkSurfaceKHR surface) : _context(context) {
	create_swap_chain(context.physical_device(), context.logical_device(), surface);
	create_image_views(context.logical_device());

	_depth_buffer.emplace(context, cp, m_swap_chain_extent.width, m_swap_chain_extent.height,
						  find_depth_format(), VK_IMAGE_TILING_OPTIMAL,
						  VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
						  VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, VK_IMAGE_ASPECT_DEPTH_BIT);
}

Swapchain::~Swapchain() { cleanup(); }

void Swapchain::recreate(CommandPool &cp, VkSurfaceKHR surface) {
	vkDeviceWaitIdle(_context.logical_device());
	cleanup();
	create_swap_chain(_context.physical_device(), _context.logical_device(), surface);
	create_image_views(_context.logical_device());

	_depth_buffer.emplace(_context, cp, m_swap_chain_extent.width, m_swap_chain_extent.height,
						  find_depth_format(), VK_IMAGE_TILING_OPTIMAL,
						  VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
						  VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, VK_IMAGE_ASPECT_DEPTH_BIT);
}

VkFormat Swapchain::surface_format() { return m_swap_chain_surface_format; }
VkExtent2D Swapchain::extent() { return m_swap_chain_extent; }
VkImageView Swapchain::image_view(uint32_t image_index) {
	return m_swap_chain_image_views[image_index];
}

VkImage Swapchain::image(uint32_t image_index) { return m_swap_chain_images[image_index]; }
VkSwapchainKHR Swapchain::swapchain() { return m_swap_chain; }

Texture& Swapchain::depth_buffer() { return _depth_buffer.value(); }

void Swapchain::cleanup() {
	for (auto image_view : m_swap_chain_image_views) {
		vkDestroyImageView(_context.logical_device(), image_view, nullptr);
	}
	vkDestroySwapchainKHR(_context.logical_device(), m_swap_chain, nullptr);
}
VkFormat Swapchain::find_depth_format() {
	return SwapChainSupportDetails::find_supported_format(
		_context.physical_device(),
		{VK_FORMAT_D32_SFLOAT, VK_FORMAT_D32_SFLOAT_S8_UINT, VK_FORMAT_D32_SFLOAT_S8_UINT},
		VK_IMAGE_TILING_OPTIMAL, VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT);
}
void Swapchain::create_swap_chain(VkPhysicalDevice physical_device, VkDevice logical_device,
								  VkSurfaceKHR surface) {
	SwapChainSupportDetails swap_chain_support =
		SwapChainSupportDetails::query_swap_chain_support_details(physical_device, surface);

	// std::cout << "Min Image Count : " << swap_chain_support.capabilities.minImageCount <<
	// std::endl; std::cout << "Max Image Count : " << swap_chain_support.capabilities.maxImageCount
	// << std::endl; std::cout << "Min Image Extent (width) : " <<
	// swap_chain_support.capabilities.minImageExtent.width << std::endl; std::cout << "Min Image
	// Extent (height) : " << swap_chain_support.capabilities.minImageExtent.height << std::endl;
	// std::cout << "Max Image Extent (width) : " <<
	// swap_chain_support.capabilities.maxImageExtent.width << std::endl; std::cout << "Max Image
	// Extent (height) : " << swap_chain_support.capabilities.maxImageExtent.height << std::endl;

	VkSurfaceFormatKHR surface_format =
		SwapChainSupportDetails::choose_swap_surface_format(swap_chain_support.formats);
	m_swap_chain_surface_format = surface_format.format;
	VkPresentModeKHR present_mode =
		SwapChainSupportDetails::choose_swap_present_mode(swap_chain_support.presentModes);
	VkExtent2D extent =
		SwapChainSupportDetails::choose_swap_extent(swap_chain_support.capabilities);
	m_swap_chain_extent = extent;
	// std::cout << "Swapchain Extent width : " << extent.width << std::endl;
	// std::cout << "Swapchain Extent height : " << extent.height << std::endl;

	uint32_t image_count = swap_chain_support.capabilities.minImageCount +
						   1;  // nombre d'images dans la file de swap chain. Ajoute 1 pour laisser
							   // temps au périphérique de terminer op. internes
	if (swap_chain_support.capabilities.maxImageCount > 0 &&
		image_count > swap_chain_support.capabilities.maxImageCount) {
		image_count = swap_chain_support.capabilities.maxImageCount;
	}

	// std::cout << "Image Count : " << image_count << std::endl;

	VkSwapchainCreateInfoKHR create_info{};
	create_info.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
	create_info.surface = surface;
	create_info.minImageCount = image_count;
	create_info.imageFormat = surface_format.format;
	create_info.imageColorSpace = surface_format.colorSpace;
	create_info.imageExtent = extent;
	create_info.imageArrayLayers = 1;  // > 1 si application 3D stéréoscopique : une image est en 3D
	// VK_IMAGE_USAGE_TRANSFER_DST_BIT instead and use a memory operation to transfer the rendered
	// image to a swap chain image (for post-processing)
	create_info.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;

	QueueFamilyIndices indices = find_queue_families(physical_device, surface);
	uint32_t queueFamilyIndices[] = {indices.graphicsFamily.value(), indices.presentFamily.value()};
	if (indices.graphicsFamily != indices.presentFamily) {
		create_info.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
		create_info.queueFamilyIndexCount = 2;
		create_info.pQueueFamilyIndices = queueFamilyIndices;
	} else {
		create_info.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
		create_info.queueFamilyIndexCount = 0;		// Optional
		create_info.pQueueFamilyIndices = nullptr;	// Optional
	}
	create_info.preTransform =
		swap_chain_support.capabilities
			.currentTransform;	// on peut spécifier des trucs comme des rotations, ou des flips
	create_info.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;

	create_info.presentMode = present_mode;
	create_info.clipped = VK_TRUE;
	create_info.oldSwapchain = VK_NULL_HANDLE;

	if (vkCreateSwapchainKHR(logical_device, &create_info, nullptr, &m_swap_chain) != VK_SUCCESS) {
		throw std::runtime_error("Failed to create swap chain");
	}

	vkGetSwapchainImagesKHR(logical_device, m_swap_chain, &image_count, nullptr);
	m_swap_chain_images.resize(image_count);
	vkGetSwapchainImagesKHR(logical_device, m_swap_chain, &image_count, m_swap_chain_images.data());
	// std::cout << "Swapchain image count : " << image_count << std::endl;
}

void Swapchain::create_image_views(VkDevice logical_device) {
	m_swap_chain_image_views.resize(m_swap_chain_images.size());
	for (size_t i = 0; i < m_swap_chain_images.size(); i++) {
		VkImageViewCreateInfo create_info{};
		create_info.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
		create_info.image = m_swap_chain_images[i];
		create_info.viewType = VK_IMAGE_VIEW_TYPE_2D;
		create_info.format = m_swap_chain_surface_format;
		create_info.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
		create_info.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
		create_info.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
		create_info.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
		create_info.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
		create_info.subresourceRange.baseMipLevel = 0;
		create_info.subresourceRange.levelCount = 1;
		create_info.subresourceRange.baseArrayLayer = 0;
		create_info.subresourceRange.layerCount = 1;
		if (vkCreateImageView(logical_device, &create_info, nullptr,
							  &m_swap_chain_image_views[i]) != VK_SUCCESS) {
			throw std::runtime_error("failed to create image views !");
		}
	}
}

bool Swapchain::acquire_image(CommandPool &cp, VkSemaphore semaphore, uint32_t* imageIndex, VkSurfaceKHR surface) {
	VkResult result = vkAcquireNextImageKHR(_context.logical_device(), m_swap_chain, UINT64_MAX,
											semaphore, VK_NULL_HANDLE, imageIndex);

	bool acquired = false;
	switch (result) {
		case VK_ERROR_OUT_OF_DATE_KHR:
			acquired = false;
			recreate(cp, surface);
			*imageIndex = (uint32_t)-1;
			break;
		case VK_SUBOPTIMAL_KHR:
		case VK_SUCCESS:
			acquired = true;
			break;
		default:
			throw std::runtime_error("Failed to acquire swap chain image!");
	}
	return acquired;
}
