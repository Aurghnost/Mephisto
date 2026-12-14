#ifndef _MEPHISTO_GPU_VULKAN_COMMANDS_H_INCLUDED
#define _MEPHISTO_GPU_VULKAN_COMMANDS_H_INCLUDED

#include <vulkan/vulkan.h>

#include "mephisto/gpu/vulkan/context.hpp"

namespace mephisto {
namespace vulkan {
class CommandPool {
   public:
	CommandPool(Context &context, VkCommandPoolCreateFlags flags) : _context(context) {
		VkCommandPoolCreateInfo poolInfo{};
		poolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
		poolInfo.flags = flags;
		poolInfo.queueFamilyIndex = _context.qfi().graphicsFamily.value();
		if (vkCreateCommandPool(context.logical_device(), &poolInfo, nullptr, &_pool) !=
			VK_SUCCESS) {
			throw std::runtime_error("Failed to create Command Pool !");
		}
	}
	CommandPool(CommandPool &&) = default;
	CommandPool(const CommandPool &) = default;
	CommandPool &operator=(CommandPool &&) = default;
	CommandPool &operator=(const CommandPool &) = default;
	~CommandPool() { vkDestroyCommandPool(_context.logical_device(), _pool, nullptr); }

	VkCommandPool pool() { return _pool; }

	/**
	 * Allocate, initialize and begin a single time use command buffer.
	 */
	VkCommandBuffer create() {
		VkCommandBufferAllocateInfo allocInfo{};
		allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
		allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
		allocInfo.commandPool = _pool;
		allocInfo.commandBufferCount = 1;

		VkCommandBuffer command_buffer;
		vkAllocateCommandBuffers(_context.logical_device(), &allocInfo, &command_buffer);

		return command_buffer;
	}

	std::vector<VkCommandBuffer> create(uint32_t count) {
		VkCommandBufferAllocateInfo allocInfo{};
		allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
		allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
		allocInfo.commandPool = _pool;
		allocInfo.commandBufferCount = count;

		std::vector<VkCommandBuffer> command_buffers;
		command_buffers.resize(count);
		vkAllocateCommandBuffers(_context.logical_device(), &allocInfo, command_buffers.data());
		return command_buffers;
	}

	template <uint32_t N>
	void create(std::array<VkCommandBuffer, N> &array) {
		VkCommandBufferAllocateInfo allocInfo{};
		allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
		allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
		allocInfo.commandPool = _pool;
		allocInfo.commandBufferCount = N;

		vkAllocateCommandBuffers(_context.logical_device(), &allocInfo, array.data());
	}

	void begin(VkCommandBuffer command_buffer) {
		VkCommandBufferBeginInfo beginInfo{};
		beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
		beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

		vkBeginCommandBuffer(command_buffer, &beginInfo);
	}

	/**
	 * End and submit a single time use command buffer.
	 */
	void submit(VkCommandBuffer command_buffer) {
		vkEndCommandBuffer(command_buffer);

		VkSubmitInfo submitInfo{};
		submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
		submitInfo.commandBufferCount = 1;
		submitInfo.pCommandBuffers = &command_buffer;

		vkQueueSubmit(_context.graphics_queue(), 1, &submitInfo, VK_NULL_HANDLE);
		vkQueueWaitIdle(_context.graphics_queue());
	}

	static void reset(VkCommandBuffer command_buffer) { vkResetCommandBuffer(command_buffer, 0); }

	void free(VkCommandBuffer command_buffer) {
		vkFreeCommandBuffers(_context.logical_device(), _pool, 1, &command_buffer);
	}

	template <uint32_t N>
	void free(std::array<VkCommandBuffer, N> &command_buffers) {
		vkFreeCommandBuffers(_context.logical_device(), _pool, 1, command_buffers.data());
	}

   private:
	Context &_context;
	VkCommandPool _pool;
};

}  // namespace vulkan
}  // namespace mephisto

#endif
