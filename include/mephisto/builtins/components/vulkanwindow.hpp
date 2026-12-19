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
#elif defined(__ANDROID__)
#endif
}

#include <mephisto/gpu/vulkan/commandpool.hpp>
#include <mephisto/gpu/vulkan/surface.hpp>
#include <mephisto/gpu/vulkan/swapchain.hpp>
#include <mephisto/input/inputevent.hpp>

#if defined(__linux__)
#include "mephisto/os/linux/x11/window.hpp"
#elif defined(_WIN32)
#include "mephisto/os/win32/some window.hpp"
#elif defined(__ANDROID__)
#include "mephisto/os/android/some window.hpp"
#endif

namespace mephisto {
using namespace vulkan;
/**
 * X11 window with vulkan support.
 * The Vulkan support is basically Vulkan Surface + Swapchain.
 */
class VulkanWindow : public Window {
   public:
	VulkanWindow(unsigned short width, unsigned short height, const char* caption, Flags flags,
				 Context& context);
	VulkanWindow(unsigned short width, unsigned short height, const char* caption, Flags flags,
				 Context& context, CommandPool& cp);
	~VulkanWindow();

	VkSurfaceKHR surface() { return _surface; }

	inline Swapchain& swapchain() { return _swapchain.value(); }

	VkFormat format() { return swapchain().surface_format(); }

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
	bool present_image(CommandPool &cp, VkSemaphore* semaphore, const uint32_t* imageIndex);

   private:
	void create_surface();

	// Graphics support
	Context& _context;					  //! Vulkan context
	Surface _surface;					  //! Vulkan connection
	std::optional<Swapchain> _swapchain;  //! Vulkan swapchain associated to the surface
};
}  // namespace mephisto
#endif
