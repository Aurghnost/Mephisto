#pragma once
#ifndef _MEPHISTO_VULKAN_BUFFER_HPP_INCLUDED
#define _MEPHISTO_VULKAN_BUFFER_HPP_INCLUDED

extern "C" {
#include <string.h>
#include <vulkan/vulkan.h>
}

#include <mephisto/gpu/vulkan/context.hpp>

namespace mephisto {
namespace vulkan {
class Buffer {
   public:
	Buffer(Context& context, VkCommandPool cp, VkDeviceSize size, VkBufferUsageFlags usage,
		   VkMemoryPropertyFlags properties);
	~Buffer() {
		vkDestroyBuffer(_context.logical_device(), _buffer, nullptr);
		vkFreeMemory(_context.logical_device(), _buffer_memory, nullptr);
	}

	void copy(const Buffer& b);

	void fill(void* data);

	inline VkBuffer buffer() const { return _buffer; }

	template <typename T>
	static Buffer from(Context& context, VkCommandPool cp, std::vector<T> v,
					   VkBufferUsageFlags usage) {
		VkDeviceSize bufferSize = sizeof(v[0]) * v.size();

		Buffer staging(context, cp, bufferSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT | usage,
					   VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

		staging.fill(v.data());

		Buffer vbo(context, cp, bufferSize, VK_BUFFER_USAGE_TRANSFER_DST_BIT | usage,
				   VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

		vbo.copy(staging);
		return vbo;
	}

   private:
	Context& _context;
	VkCommandPool _cp;
	VkDeviceSize _size;
	VkBuffer _buffer;
	VkDeviceMemory _buffer_memory;
};
}  // namespace vulkan
}  // namespace mephisto

#endif
