#include "mephisto/gpu/vulkan/buffer.hpp"

using namespace mephisto;
using namespace vulkan;

uint32_t Buffer::find_memory_type(VkPhysicalDevice physical_device, uint32_t typeFilter,
								  VkMemoryPropertyFlags properties) {
	VkPhysicalDeviceMemoryProperties memProperties;
	vkGetPhysicalDeviceMemoryProperties(physical_device, &memProperties);

	for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++) {
		if (typeFilter & (1 << i) &&
			(memProperties.memoryTypes[i].propertyFlags & properties) == properties) {
			return i;
		}
	}
	throw std::runtime_error("Failed to find suitable memory type !");
}

Buffer::Buffer(Context& context, VkDeviceSize size, VkBufferUsageFlags usage,
			   VkMemoryPropertyFlags properties)
	: _context(context), _size(size) {
	VkBufferCreateInfo buffer_info{};
	buffer_info.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	buffer_info.size = size;
	buffer_info.usage = usage;
	buffer_info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

	if (vkCreateBuffer(_context.logical_device(), &buffer_info, nullptr, &_buffer) != VK_SUCCESS) {
		throw std::runtime_error("Failed to create vertex buffer !");
	}

	VkMemoryRequirements memRequirements;
	vkGetBufferMemoryRequirements(_context.logical_device(), _buffer, &memRequirements);

	VkMemoryAllocateInfo allocInfo{};
	allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
	allocInfo.allocationSize = memRequirements.size;
	allocInfo.memoryTypeIndex =
		find_memory_type(_context.physical_device(), memRequirements.memoryTypeBits, properties);

	// TODO : limiter le nombre de vkAllocateMemory pour toutes les ressources avec un allocateur
	// maison
	if (vkAllocateMemory(_context.logical_device(), &allocInfo, nullptr, &_buffer_memory) !=
		VK_SUCCESS) {
		throw std::runtime_error("Failed to allocate vertex buffer memory !");
	}
	vkBindBufferMemory(_context.logical_device(), _buffer, _buffer_memory,
					   0);	// 0 : offset within region of memory
}

void Buffer::copy(const Buffer& src, CommandPool& cp) {
	VkCommandBuffer command_buffer = cp.create();
	cp.begin(command_buffer);

	VkBufferCopy copyRegion{};
	copyRegion.srcOffset = 0;  // Optional
	copyRegion.dstOffset = 0;  // Optional
	copyRegion.size = src._size;
	vkCmdCopyBuffer(command_buffer, src._buffer, _buffer, 1, &copyRegion);

	cp.submit(command_buffer);
	cp.free(command_buffer);
}

Buffer& Buffer::maps_to(void** data_ptr) {
	vkMapMemory(_context.logical_device(), _buffer_memory, 0, _size, 0, data_ptr);
	return *this;
}

void Buffer::unmap() { vkUnmapMemory(_context.logical_device(), _buffer_memory); }

void Buffer::fill(const void* data, std::size_t nb_bytes) {
	void* tmp;
	vkMapMemory(_context.logical_device(), _buffer_memory, 0, _size, 0, &tmp);
	memcpy(tmp, data, (nb_bytes > _size) ? (size_t)_size : nb_bytes);
	vkUnmapMemory(_context.logical_device(), _buffer_memory);
}

Buffer::~Buffer() {
	vkDestroyBuffer(_context.logical_device(), _buffer, nullptr);
	vkFreeMemory(_context.logical_device(), _buffer_memory, nullptr);
}
