#include "mephisto/window/vulkanwindow.hpp"

using namespace mephisto;
using namespace vulkan;

VulkanWindow::VulkanWindow(unsigned short width, unsigned short height, const char* caption, Flags flags,
		Context& context) : Window(width, height, caption, flags), _vulkan{context = context}
{
	create_surface();
	if (!(flags & Flags::NoMap)) {
		initialize();
	}
}

VulkanWindow::~VulkanWindow() {
	if (!(flags() & Flags::NoMap)) {
		_vulkan.swapchain.cleanup(_vulkan.context.logical_device());
	}
	vkDestroySurfaceKHR(_vulkan.context.instance(), _vulkan.surface, nullptr);
}

void VulkanWindow::create_surface() {
#if defined(__linux__)
	VkXcbSurfaceCreateInfoKHR surfaceInfo{};

	surfaceInfo.sType =
		VK_STRUCTURE_TYPE_XCB_SURFACE_CREATE_INFO_KHR;

	surfaceInfo.connection = connection();
	surfaceInfo.window = window();

	_vulkan.surface = VK_NULL_HANDLE;

	VkResult result = vkCreateXcbSurfaceKHR(
		_vulkan.context.instance(),
		&surfaceInfo,
		nullptr,
		&_vulkan.surface
	);
	if (result != VK_SUCCESS) {
		throw std::runtime_error("Failed to create XCB surface");
	}
#endif
}
