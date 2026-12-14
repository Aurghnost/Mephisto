#include "mephisto/builtins/components/vulkanwindow.hpp"

using namespace mephisto;
using namespace vulkan;

VulkanWindow::VulkanWindow(unsigned short width, unsigned short height, const char* caption,
						   Flags flags, Context& context)
	: Window(width, height, caption, flags), _context(context) {
	create_surface();
	if (!flags.test(Flags::Unmapped)) {
		initialize();
	}
}

VulkanWindow::~VulkanWindow() {
	if (!flags().test(Flags::Unmapped)) {
		_swapchain.cleanup(_context.logical_device());
	}
	vkDestroySurfaceKHR(_context.instance(), _surface, nullptr);
}

void VulkanWindow::create_surface() {
#if defined(__linux__)
	VkXcbSurfaceCreateInfoKHR surfaceInfo{};

	surfaceInfo.sType = VK_STRUCTURE_TYPE_XCB_SURFACE_CREATE_INFO_KHR;

	surfaceInfo.connection = connection();
	surfaceInfo.window = window();

	_surface = VK_NULL_HANDLE;

	VkResult result = vkCreateXcbSurfaceKHR(_context.instance(), &surfaceInfo, nullptr, &_surface);
	if (result != VK_SUCCESS) {
		throw std::runtime_error("Failed to create XCB surface");
	}
#endif
}

bool VulkanWindow::acquire_swapchain_image(VkSemaphore semaphore, uint32_t* imageIndex) {
	VkResult result = vkAcquireNextImageKHR(_context.logical_device(), _swapchain.get_swapchain(),
											UINT64_MAX, semaphore, VK_NULL_HANDLE, imageIndex);

	bool acquired = false;
	switch (result) {
		case VK_ERROR_OUT_OF_DATE_KHR:
			acquired = false;
			_swapchain.recreate(&_context, _surface);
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

bool VulkanWindow::present_image(VkSemaphore* semaphore, const uint32_t* imageIndex) {
	VkPresentInfoKHR presentInfo{};
	presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;

	presentInfo.waitSemaphoreCount = 1;
	presentInfo.pWaitSemaphores = semaphore;

	VkSwapchainKHR swapChains[] = {_swapchain.get_swapchain()};
	presentInfo.swapchainCount = 1;
	presentInfo.pSwapchains = swapChains;
	presentInfo.pImageIndices = imageIndex;
	presentInfo.pResults = nullptr;	 // Optional
	VkResult result = vkQueuePresentKHR(_context.present_queue(), &presentInfo);

	bool presented = false;
	switch (result) {
		case VK_ERROR_OUT_OF_DATE_KHR:
		case VK_SUBOPTIMAL_KHR:
			presented = false;
			break;
		case VK_SUCCESS:
			presented = true;
			break;
		default:
			throw std::runtime_error("Failed to preesent swap chain image!");
	}
	if (inputevent.test(InputEvent::Resized) || !presented) {
		_swapchain.recreate(&_context, _surface);
	}
	return presented;
}
