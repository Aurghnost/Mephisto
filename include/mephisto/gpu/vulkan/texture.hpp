#ifndef _MEPHISTO_GPU_VULKAN_TEXTURE_H_INCLUDED
#define _MEPHISTO_GPU_VULKAN_TEXTURE_H_INCLUDED

#include "mephisto/gpu/vulkan/buffer.hpp"
#include "mephisto/gpu/vulkan/context.hpp"
#include "mephisto/image/image.hpp"

namespace mephisto {
namespace vulkan {
class Texture {
   public:
	Texture(Context &context, CommandPool &cp, Image img);
	Texture(Texture &&) = default;
	Texture(const Texture &) = default;
	Texture &operator=(Texture &&) = default;
	Texture &operator=(const Texture &) = default;
	~Texture();

	VkImage image() { return _texture; }
	VkFormat format() { return _format; }

   private:
	Context &_context;
	VkImage _texture;
	VkFormat _format;
	VkDeviceMemory _texture_memory;

	void create_image(CommandPool &cp, uint32_t width, uint32_t height, VkImageTiling tiling,
					  VkImageUsageFlags usage, VkMemoryPropertyFlags properties);
	void transition_image_layout(CommandPool &cp, VkImageLayout oldLayout, VkImageLayout newLayout);
	void copy_buffer_to_image(CommandPool &cp, VkBuffer buffer, uint32_t width, uint32_t height);
};
}  // namespace vulkan
}  // namespace mephisto

#endif
