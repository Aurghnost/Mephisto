#pragma once
#ifndef _MEPHISTO_VULKANCONTEXT_HPP_INCLUDED
#define _MEPHISTO_VULKANCONTEXT_HPP_INCLUDED

#include <vulkan/vulkan.h>

#include <cstring>
#include <iostream>
#include <map>
#include <mephisto/gpu/vulkan/queuefamily.hpp>
#include <mephisto/gpu/vulkan/swapchainsupport.hpp>
#include <set>

namespace mephisto {
namespace vulkan {
class Context {
   public:
	Context(const Context&) = default;
	Context();
	~Context();
	inline VkInstance instance() { return _instance; }

	inline VkPhysicalDevice physical_device() { return _physical_device; }

	inline VkDevice logical_device() { return _logical_device; }

	// inline VkRenderPass render_pass() { return _render_pass; }

	inline VkFormat format() { return _surface_format.format; }

	inline VkQueue graphics_queue() { return _graphics_queue; }

	inline VkQueue present_queue() { return _present_queue; }

	inline QueueFamilyIndices qfi() { return _qfi; }

   private:
	VkInstance _instance;
	VkPhysicalDevice _physical_device;
	VkDevice _logical_device;

	QueueFamilyIndices _qfi;

	// probably possible to put that somewhere else:
	VkRenderPass _render_pass;

	SwapChainSupportDetails _swapchain_support;
	VkSurfaceFormatKHR _surface_format;

	VkQueue _graphics_queue;  // -> for rendering
	VkQueue _present_queue;	  // -> for swapchain (presenting on surface)
	///////////////////////////////////////////////////////////////////////////////////////////

	bool check_device_extensions(VkPhysicalDevice device);
	int rate_device_suitability(VkPhysicalDevice device, VkSurfaceKHR surface);
	VkRenderPass create_render_pass();
	VkInstance create_instance();
	VkPhysicalDevice pick_physical_device(VkSurfaceKHR surface);
	VkDevice create_logical_device();
};
}  // namespace vulkan
}  // namespace mephisto

#endif
