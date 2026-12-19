#ifndef _MEPHISTO_GPU_VULKAN_TEXTURE_H_INCLUDED
#define _MEPHISTO_GPU_VULKAN_TEXTURE_H_INCLUDED

#include "mephisto/gpu/vulkan/buffer.hpp"
#include "mephisto/gpu/vulkan/context.hpp"
#include "mephisto/image/image.hpp"

namespace mephisto {
namespace vulkan {
class Texture {
   public:
	Texture() = default;
	Texture(Context &context, CommandPool &cp, Image& img);
	Texture(Context &context, CommandPool &cp, uint32_t width, uint32_t height, VkFormat format,
			VkImageTiling tiling, VkImageUsageFlags usage, VkMemoryPropertyFlags properties,
			VkImageAspectFlagBits access_mask);
	Texture(Texture &&) = default;
	Texture(const Texture &) = default;
	Texture &operator=(Texture &&) = default;
	Texture &operator=(const Texture &) = default;
	~Texture();

	VkImage image() { return _texture; }
	VkFormat format() { return _format; }
	VkImageView view() { return _texture_view; }

	void create_image_view(VkImageAspectFlagBits access_mask);

   private:
	Context &_context;
	VkImage _texture;
	VkFormat _format;
	VkDeviceMemory _texture_memory;
	VkImageView _texture_view;

	void create_image(CommandPool &cp, uint32_t width, uint32_t height, VkImageTiling tiling,
					  VkImageUsageFlags usage, VkMemoryPropertyFlags properties);
	void copy_buffer_to_image(CommandPool &cp, VkBuffer buffer, uint32_t width, uint32_t height);
};
}  // namespace vulkan
}  // namespace mephisto

#endif
