#pragma once
#ifndef _MEPHISTO_SYSTEM_WINDOW_HPP_INCLUDED
#define _MEPHISTO_SYSTEM_WINDOW_HPP_INCLUDED

#include <cstring>
#include <stdexcept>

extern "C" {
#include <vulkan/vulkan.h>
#if defined(_WIN32)
#elif defined(__linux__)
#include <mephisto/input/xkb.h>
#include <xcb/sync.h>
#include <xcb/xcb.h>
#define VK_USE_PLATFORM_XCB_KHR
#include <vulkan/vulkan_xcb.h>
#elif defined(__ANDROID__)
#endif
}

#include <mephisto/input/inputevent.hpp>

#include <mephisto/vulkan/swapchain.hpp>

#include "mephisto/window/x11/x11.hpp"

namespace mephisto {
	using namespace vulkan;
	class VulkanWindow : public Window {
   public:
	VulkanWindow(unsigned short width, unsigned short height, const char* caption, Flags flags,
		   Context& context);
	~VulkanWindow();

	VkSurfaceKHR surface() { return _vulkan.surface; }

	void initialize() { _vulkan.swapchain.create(&_vulkan.context, _vulkan.surface); }

	inline Swapchain& swapchain() { return _vulkan.swapchain; }

   private:
	void create_surface();

	// Graphics support
	struct {
		Context& context;
		VkSurfaceKHR surface;

		Swapchain swapchain;
	} _vulkan;
};
}  // namespace mephisto
#endif
