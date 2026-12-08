#pragma once
#ifndef _MEPHISTO_VULKANCONTEXT_HPP_INCLUDED
#define _MEPHISTO_VULKANCONTEXT_HPP_INCLUDED

#include <vulkan/vulkan.h>

#include <cstring>
#include <iostream>
#include <map>
#include <mephisto/vulkan/queuefamily.hpp>
#include <mephisto/vulkan/swapchainsupport.hpp>
#include <set>

namespace mephisto {
namespace vulkan {
class Context {
   public:
	Context(const Context&) = default;
	Context();
	~Context();
	void initialize(VkSurfaceKHR surface) {
		setup_debug_messenger();
		pick_physical_device(
			surface);  // indépendant de fenêtre (seulement de système de fenêtrage)
		create_logical_device();
		create_render_pass();
		initialized = true;
	}

	bool initialized;

	inline VkInstance instance() { return _instance; }

	inline VkPhysicalDevice physical_device() { return _physical_device; }

	inline VkDevice logical_device() { return _logical_device; }

	inline VkRenderPass render_pass() { return _render_pass; }

	inline VkFormat format() { return _surface_format.format; }

	inline VkQueue graphics_queue() { return _graphics_queue; }

	inline VkQueue present_queue() { return _present_queue; }

	inline QueueFamilyIndices qfi() { return _qfi; }

   private:
	VkInstance _instance;
	VkPhysicalDevice _physical_device;
	VkDevice _logical_device;
	QueueFamilyIndices _qfi;

	// Probablement possible de ranger autre part :
	VkRenderPass _render_pass;

	SwapChainSupportDetails _swapchain_support;
	VkSurfaceFormatKHR _surface_format;

	// Ça n'a rien à foutre là : (TODO URGENT pour éviter les bugs, notamment à la destruction)
	// ce sont des outils nécessaires pour :
	// le rendu
	// les transferts mémoire
	// de manière général, les "ordres"

	// ça peut être que c'est ok que ce soit là
	VkQueue _graphics_queue;  // -> pour le rendu
	VkQueue _present_queue;	  // -> pour la swapchain (presenting on surface)
	///////////////////////////////////////////////////////////////////////////////////////////

	bool check_device_extensions(VkPhysicalDevice device);
	int rate_device_suitability(VkPhysicalDevice device, VkSurfaceKHR surface);
	void create_render_pass();
	void create_instance();
	void setup_debug_messenger();
	void pick_physical_device(VkSurfaceKHR surface);
	void create_logical_device();
	void create_command_pool();
};
}  // namespace vulkan
}  // namespace mephisto

#endif
