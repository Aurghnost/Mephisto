#ifndef _MEPHISTO_GPU_VULKAN_TEXTURE_H_INCLUDED
#define _MEPHISTO_GPU_VULKAN_TEXTURE_H_INCLUDED

#include "mephisto/gpu/vulkan/buffer.hpp"
#include "mephisto/gpu/vulkan/context.hpp"
#include "mephisto/image/image.hpp"

namespace mephisto {
namespace vulkan {
/**
 * GPU image storage.
 */
class Texture {
   public:
	Texture() = default;
	/**
	 * Constructs the texture using a CPU loaded image.
	 */
	Texture(Context &context, CommandPool &cp, Image& img);

	/**
	 * Constructs the texture using manually specified parameters.
	 *
	 * @note this is useful for depth image or things like that
	 */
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
	Context &_context; //! Vulkan operating context
	VkImage _texture; //! GPU image reference
	VkFormat _format; //! GPU image used format
	VkDeviceMemory _texture_memory; //! GPU actual memory storage reference
	VkImageView _texture_view; //! GPU image view

	void create_image(CommandPool &cp, uint32_t width, uint32_t height, VkImageTiling tiling,
					  VkImageUsageFlags usage, VkMemoryPropertyFlags properties);

	/**
	 * Copy a buffer's data to this image.
	 */
	void copy_buffer_to_image(CommandPool &cp, VkBuffer buffer, uint32_t width, uint32_t height);
};
}  // namespace vulkan
}  // namespace mephisto

#endif
