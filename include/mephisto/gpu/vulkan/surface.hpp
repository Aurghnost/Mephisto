#ifndef _MEPHISTO_GPU_VULKAN_SURFACE_H_INCLUDED
#define _MEPHISTO_GPU_VULKAN_SURFACE_H_INCLUDED

#include <vulkan/vulkan.h>

#if defined(__linux__)
#include <xcb/xcb.h>
#define VK_USE_PLATFORM_XCB_KHR
#include <vulkan/vulkan_xcb.h>
#endif

namespace mephisto {
namespace vulkan {
class Surface {
   public:
#if defined(__linux__)
	Surface(xcb_connection_t* connection, xcb_window_t window, VkInstance instance)
		: _instance(instance) {
		VkXcbSurfaceCreateInfoKHR surfaceInfo{};

		surfaceInfo.sType = VK_STRUCTURE_TYPE_XCB_SURFACE_CREATE_INFO_KHR;

		surfaceInfo.connection = connection;
		surfaceInfo.window = window;

		_surface = VK_NULL_HANDLE;

		VkResult result = vkCreateXcbSurfaceKHR(instance, &surfaceInfo, nullptr, &_surface);
		if (result != VK_SUCCESS) {
			throw std::runtime_error("Failed to create XCB surface");
		}
	}
#endif
	~Surface() { vkDestroySurfaceKHR(_instance, _surface, nullptr); }
	operator VkSurfaceKHR() const { return _surface; }

   private:
	VkInstance _instance;
	VkSurfaceKHR _surface;
};
}  // namespace vulkan
}  // namespace mephisto
#endif
