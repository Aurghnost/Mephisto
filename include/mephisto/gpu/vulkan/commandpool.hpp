#ifndef _MEPHISTO_GPU_VULKAN_COMMANDS_H_INCLUDED
#define _MEPHISTO_GPU_VULKAN_COMMANDS_H_INCLUDED

#include <vulkan/vulkan.h>

#include "mephisto/gpu/vulkan/context.hpp"

namespace mephisto {
namespace vulkan {
class CommandPool {
   public:
	CommandPool(Context &context, VkCommandPoolCreateFlags flags);
	CommandPool(CommandPool &&) = default;
	CommandPool(const CommandPool &) = default;
	CommandPool &operator=(CommandPool &&) = default;
	CommandPool &operator=(const CommandPool &) = default;
	~CommandPool();

	VkCommandPool pool() { return _pool; }

	/**
	 * Allocate, initialize and begin a single time use command buffer.
	 */
	VkCommandBuffer create();

	std::vector<VkCommandBuffer> create(uint32_t count);

	template <uint32_t N>
	void create(std::array<VkCommandBuffer, N> &array) {
		VkCommandBufferAllocateInfo allocInfo{};
		allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
		allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
		allocInfo.commandPool = _pool;
		allocInfo.commandBufferCount = N;

		vkAllocateCommandBuffers(_context.logical_device(), &allocInfo, array.data());
	}

	void begin(VkCommandBuffer command_buffer);

	/**
	 * End and submit a single time use command buffer.
	 */
	void submit(VkCommandBuffer command_buffer);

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
