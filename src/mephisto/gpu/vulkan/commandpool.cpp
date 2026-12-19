#include "mephisto/gpu/vulkan/commandpool.hpp"

using namespace mephisto;
using namespace vulkan;

CommandPool::CommandPool(Context &context, VkCommandPoolCreateFlags flags) : _context(context) {
	VkCommandPoolCreateInfo poolInfo{};
	poolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
	poolInfo.flags = flags;
	poolInfo.queueFamilyIndex = _context.qfi().graphicsFamily.value();
	if (vkCreateCommandPool(context.logical_device(), &poolInfo, nullptr, &_pool) != VK_SUCCESS) {
		throw std::runtime_error("Failed to create Command Pool !");
	}
}

CommandPool::~CommandPool() { vkDestroyCommandPool(_context.logical_device(), _pool, nullptr); }

VkCommandBuffer CommandPool::create() {
	VkCommandBufferAllocateInfo allocInfo{};
	allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
	allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
	allocInfo.commandPool = _pool;
	allocInfo.commandBufferCount = 1;

	VkCommandBuffer command_buffer;
	vkAllocateCommandBuffers(_context.logical_device(), &allocInfo, &command_buffer);

	return command_buffer;
}

void CommandPool::free(VkCommandBuffer command_buffer) {
	vkFreeCommandBuffers(_context.logical_device(), _pool, 1, &command_buffer);
}

std::vector<VkCommandBuffer> CommandPool::create(uint32_t count) {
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

void CommandPool::free(std::vector<VkCommandBuffer> buffers) {
	vkFreeCommandBuffers(_context.logical_device(), _pool, (uint32_t)buffers.size(), buffers.data());
}

void CommandPool::begin(VkCommandBuffer command_buffer) {
	VkCommandBufferBeginInfo beginInfo{};
	beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
	beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

	vkBeginCommandBuffer(command_buffer, &beginInfo);
}

void CommandPool::submit(VkCommandBuffer command_buffer) {
	vkEndCommandBuffer(command_buffer);

	VkSubmitInfo submitInfo{};
	submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
	submitInfo.commandBufferCount = 1;
	submitInfo.pCommandBuffers = &command_buffer;

	vkQueueSubmit(_context.graphics_queue(), 1, &submitInfo, VK_NULL_HANDLE);
	vkQueueWaitIdle(_context.graphics_queue());
}
