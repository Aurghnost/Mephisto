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
	 * Allocates and initializes a single time use command buffer.
	 */
	VkCommandBuffer create();

	/**
	 * Allocates and initializes multiple command buffers.
	 */
	std::vector<VkCommandBuffer> create(uint32_t count);

	/**
	 * Allocates and initializes N command buffers.
	 */
	template <uint32_t N>
	void create(std::array<VkCommandBuffer, N> &array) {
		VkCommandBufferAllocateInfo allocInfo{};
		allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
		allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
		allocInfo.commandPool = _pool;
		allocInfo.commandBufferCount = N;

		vkAllocateCommandBuffers(_context.logical_device(), &allocInfo, array.data());
	}

	/**
	 * Enter a command buffer recording state
	 */
	void begin(VkCommandBuffer command_buffer);

	/**
	 * End and submit a single time use command buffer.
	 */
	void submit(VkCommandBuffer command_buffer);

	static void reset(VkCommandBuffer command_buffer) { vkResetCommandBuffer(command_buffer, 0); }

	/**
	 * Free a single buffer in the command pool
	 */
	void free(VkCommandBuffer command_buffer);

	/**
	 * Free multiple buffers in the command pool
	 */
	void free(std::vector<VkCommandBuffer> buffers);

	/**
	 * Free N buffers in the command pool
	 */
	template <uint32_t N>
	void free(std::array<VkCommandBuffer, N> &command_buffers) {
		vkFreeCommandBuffers(_context.logical_device(), _pool, N, command_buffers.data());
	}

   private:
	Context &_context; //! Vulkan operating context
	VkCommandPool _pool; //! Vulkan command pool reference
};

}  // namespace vulkan
}  // namespace mephisto

#endif
