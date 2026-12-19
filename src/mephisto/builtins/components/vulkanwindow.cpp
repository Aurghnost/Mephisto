#include "mephisto/builtins/components/vulkanwindow.hpp"

using namespace mephisto;
using namespace vulkan;

VulkanWindow::VulkanWindow(unsigned short width, unsigned short height, const char* caption,
						   Flags flags, Context& context)
	: Window(width, height, caption, flags),
	  _context(context),
#if defined(__linux__)
	  _surface(connection(), window(), context.instance())
#endif
{
	if (!flags.test(Flags::Unmapped)) {
		throw std::runtime_error("A commandpool should be provided to a Mapped VulkanWindow.");
	}
}

VulkanWindow::VulkanWindow(unsigned short width, unsigned short height, const char* caption,
						   Flags flags, Context& context, CommandPool& cp)
	: Window(width, height, caption, flags),
	  _context(context),
#if defined(__linux__)
	  _surface(connection(), window(), context.instance())
#endif
{
	if (!flags.test(Flags::Unmapped)) {
		_swapchain.emplace(context, cp, _surface);
		swapchain();
	}
}

VulkanWindow::~VulkanWindow() {}

bool VulkanWindow::present_image(CommandPool &cp, VkSemaphore* semaphore, const uint32_t* imageIndex) {
	Swapchain& swapchain = _swapchain.value();

	VkPresentInfoKHR presentInfo{};
	presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;

	presentInfo.waitSemaphoreCount = 1;
	presentInfo.pWaitSemaphores = semaphore;

	VkSwapchainKHR swapChains[] = {swapchain.swapchain()};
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
		swapchain.recreate(cp, _surface);
	}
	return presented;
}
