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
/**
 * GPU readable memory storage, used to share data between CPU and GPU.
 */
class Buffer {
   public:
	Buffer(Context& context, VkDeviceSize size, VkBufferUsageFlags usage,
		   VkMemoryPropertyFlags properties);
	Buffer(Buffer&&) = default;
	Buffer(const Buffer&) = delete;
	Buffer& operator=(Buffer&&) = default;
	Buffer& operator=(const Buffer&) = default;
	~Buffer();

	VkDeviceSize size() const {return _size;}

	/**
	 * Maps the buffer memory to a pointer, allowing to read/write buffer using this pointer.
	 *
	 * @warning The buffer needs operations permissions/usage.
	 */
	Buffer& maps_to(void** data_ptr);

	/**
	 * Unmap the buffer from any pointer mapped to it.
	 */
	void unmap();

	/**
	 * Copy a buffer into this buffer
	 */
	void copy(const Buffer& src, CommandPool& cp);

	/**
	 * Copy up to nb_bytes bytes from address data to the buffer.
	 * The mapping is done by the procedure and doesn't need manual mapping to the data.
	 *
	 * @note if _size < nb_bytes, only _size bytes are copied
	 */
	void fill(const void* data, VkDeviceSize nb_bytes);

	/**
	 * @returns Vulkan reference to the buffer
	 */
	inline VkBuffer buffer() const { return _buffer; }

	/**
	 * Constructs a buffer from a data array
	 */
	template <typename T>
	static Buffer from(Context& context, CommandPool& cp, std::vector<T> v,
					   VkBufferUsageFlags usage) {
		VkDeviceSize bufferSize = sizeof(v[0]) * v.size();

		Buffer staging(context, bufferSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT | usage,
					   VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

		staging.fill(v.data(), bufferSize);

		Buffer vbo(context, bufferSize, VK_BUFFER_USAGE_TRANSFER_DST_BIT | usage,
				   VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

		vbo.copy(staging, cp);
		return vbo;
	}

	static uint32_t find_memory_type(VkPhysicalDevice physical_device, uint32_t typeFilter,
									 VkMemoryPropertyFlags properties);

   private:
	Context& _context; //! Vulkan global context
	VkDeviceSize _size; //! Size of the buffer in bytes
	VkBuffer _buffer; //! Vulkan reference to the buffer
	VkDeviceMemory _buffer_memory; //! Vulkan memory region reference
};
}  // namespace vulkan
}  // namespace mephisto

#endif
