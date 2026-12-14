#pragma once
#ifndef _MEPHISTO_VULKAN_BUFFER_HPP_INCLUDED
#define _MEPHISTO_VULKAN_BUFFER_HPP_INCLUDED

extern "C" {
#include <string.h>
#include <vulkan/vulkan.h>
}

#include <mephisto/gpu/vulkan/commandpool.hpp>
#include <mephisto/gpu/vulkan/context.hpp>

namespace mephisto {
namespace vulkan {
class Buffer {
   public:
	Buffer(Context& context, VkDeviceSize size, VkBufferUsageFlags usage,
		   VkMemoryPropertyFlags properties);
	Buffer(Buffer&&) = default;
	Buffer(const Buffer&) = delete;
	Buffer& operator=(Buffer&&) = default;
	Buffer& operator=(const Buffer&) = default;
	~Buffer() {
		vkDestroyBuffer(_context.logical_device(), _buffer, nullptr);
		vkFreeMemory(_context.logical_device(), _buffer_memory, nullptr);
	}

	Buffer& maps_to(void** data_ptr);

	void unmap();

	void copy(const Buffer& b, CommandPool& cp);

	void fill(void* data);

	inline VkBuffer buffer() const { return _buffer; }

	template <typename T>
	static Buffer from(Context& context, CommandPool& cp, std::vector<T> v,
					   VkBufferUsageFlags usage) {
		VkDeviceSize bufferSize = sizeof(v[0]) * v.size();

		Buffer staging(context, bufferSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT | usage,
					   VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

		staging.fill(v.data());

		Buffer vbo(context, bufferSize, VK_BUFFER_USAGE_TRANSFER_DST_BIT | usage,
				   VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

		vbo.copy(staging, cp);
		return vbo;
	}

	static uint32_t find_memory_type(VkPhysicalDevice physical_device, uint32_t typeFilter,
									 VkMemoryPropertyFlags properties);

   private:
	Context& _context;
	VkDeviceSize _size;
	VkBuffer _buffer;
	VkDeviceMemory _buffer_memory;
};
}  // namespace vulkan
}  // namespace mephisto

#endif
