#pragma once
#ifndef _MEPHISTO_SWAPCHAIN_HPP_INCLUDED
#define _MEPHISTO_SWAPCHAIN_HPP_INCLUDED

#include <iostream>
#include <vector>

#define VK_USE_PLATFORM_XCB_KHR
#include <vulkan/vulkan.h>
#include <xcb/xcb.h>
#if defined(_WIN32)
#include <vulkan/vulkan_win32.h>
#elif defined(__linux__)
#include <vulkan/vulkan_xcb.h>
#elif defined(__ANDROID__)
#include <vulkan/vulkan_android.h>
#endif

#include <mephisto/gpu/vulkan/context.hpp>
#include <mephisto/gpu/vulkan/queuefamily.hpp>
#include <mephisto/gpu/vulkan/swapchainsupport.hpp>
#include <mephisto/gpu/vulkan/texture.hpp>

namespace mephisto {
namespace vulkan {

class Swapchain {
   public:
	Swapchain() = delete;
	Swapchain(Context& context, CommandPool& cp, VkSurfaceKHR surface);
	~Swapchain();

	void recreate(CommandPool &cp, VkSurfaceKHR surface);

	VkFormat surface_format();
	VkExtent2D extent();
	VkImageView image_view(uint32_t image_index);
	VkImage image(uint32_t image_index);

	Texture& depth_buffer();

	VkSwapchainKHR swapchain();

	/**
	 * Fetch the next swapchain image on which to render.
	 * Swapchain is recreated on Error OUT OF DATE.
	 * @param[in, out] semaphore GPU semaphore  synchronizer
	 * @param[out] imageIndex Index in the swapchain of the image to render, -1 if no image is found
	 * @returns true iff valid image is found, false otherwise
	 *
	 * @warning if no image is found, rendering must not be realized on this window swapchain
	 *
	 * @note Throws exception on currently not handled errors
	 */
	bool acquire_image(CommandPool &cp, VkSemaphore semaphore, uint32_t* imageIndex, VkSurfaceKHR surface);

   private:
	void cleanup();
	void create_swap_chain(VkPhysicalDevice physical_device, VkDevice logical_device,
						   VkSurfaceKHR surface);
	void create_image_views(VkDevice logical_device);

	VkFormat find_depth_format();

	Context& _context;
	VkSwapchainKHR m_swap_chain;
	std::vector<VkImage> m_swap_chain_images;
	VkFormat m_swap_chain_surface_format;
	VkExtent2D m_swap_chain_extent;
	std::vector<VkImageView> m_swap_chain_image_views;

	std::optional<Texture> _depth_buffer;
};
}  // namespace vulkan
}  // namespace mephisto

#endif
