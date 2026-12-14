#pragma once
#ifndef _MEPHISTO_SYSTEM_WINDOW_HPP_INCLUDED
#define _MEPHISTO_SYSTEM_WINDOW_HPP_INCLUDED

#include <cstring>
#include <stdexcept>

extern "C" {
#include <vulkan/vulkan.h>
#if defined(_WIN32)
#elif defined(__linux__)
#include <mephisto/os/linux/x11/xkb.h>
#include <xcb/sync.h>
#include <xcb/xcb.h>
#define VK_USE_PLATFORM_XCB_KHR
#include <vulkan/vulkan_xcb.h>
#elif defined(__ANDROID__)
#endif
}

#include <mephisto/gpu/vulkan/swapchain.hpp>
#include <mephisto/input/inputevent.hpp>

#include "mephisto/os/linux/x11/window.hpp"

namespace mephisto {
using namespace vulkan;
/**
 * X11 window with vulkan support
 */
class VulkanWindow : public Window {
   public:
	VulkanWindow(unsigned short width, unsigned short height, const char* caption, Flags flags,
				 Context& context);
	~VulkanWindow();

	VkSurfaceKHR surface() { return _surface; }

	VkFormat format() { return _swapchain.surface_format(); }

	void initialize() { _swapchain.create(&_context, _surface); }

	inline Swapchain& swapchain() { return _swapchain; }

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
	bool acquire_swapchain_image(VkSemaphore semaphore, uint32_t* imageIndex);

	/**
	 * Actually present the swapchain current image on the surface.
	 * Swapchain is recreated on window resize event, Error OUT OF DATE or SUBOPTIMAL
	 * @param[in, out] semaphore GPU semaphore  synchronizer
	 * @params[in] imageIndex Index of the swapchain image to be presented
	 * @returns true iff the swapchain chain image got successfully presented on surface, false
	 * otherwise
	 *
	 * @note Throws exception on currently not handled errors
	 */
	bool present_image(VkSemaphore* semaphore, const uint32_t* imageIndex);

   private:
	void create_surface();

	// Graphics support
	Context& _context;		//! Vulkan context
	VkSurfaceKHR _surface;	//! Vulkan/X11 connection
	Swapchain _swapchain;	//! Vulkan swapchain associated to the surface
};
}  // namespace mephisto
#endif
