#include "mephisto/gpu/vulkan/texture.hpp"

#include "mephisto/gpu/vulkan/utils.hpp"

using namespace mephisto;
using namespace vulkan;

Texture::Texture(Context& context, CommandPool& cp, uint32_t width, uint32_t height,
				 VkFormat format, VkImageTiling tiling, VkImageUsageFlags usage,
				 VkMemoryPropertyFlags properties, VkImageAspectFlagBits aspect_mask)
	: _context(context), _format(format) {
	create_image(cp, width, height, tiling, usage, properties);
	create_image_view(aspect_mask);
}

Texture::Texture(Context& context, CommandPool& cp, Image& img) : _context(context) {
	Buffer staging =
		Buffer(context, img.size(), VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
			   VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

	staging.fill((void*)(img.data()), img.size());

	switch (img.depth()) {
		case 32:
			_format = VK_FORMAT_R8G8B8A8_SRGB;
			break;
		default:
			throw std::runtime_error("Image depth is not supported.");
	}

	create_image(cp, img.width(), img.height(), VK_IMAGE_TILING_OPTIMAL,
				 VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
				 VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

	transition_image_layout(cp, _texture, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_UNDEFINED,
							VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 0, VK_ACCESS_TRANSFER_WRITE_BIT,
							VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT);
	copy_buffer_to_image(cp, staging.buffer(), img.width(), img.height());
	transition_image_layout(cp, _texture, VK_IMAGE_ASPECT_COLOR_BIT,
							VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
							VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_ACCESS_TRANSFER_WRITE_BIT,
							VK_ACCESS_SHADER_READ_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT,
							VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT);

	create_image_view(VK_IMAGE_ASPECT_COLOR_BIT);
}

Texture::~Texture() {
	vkDestroyImageView(_context.logical_device(), _texture_view, nullptr);
	vkDestroyImage(_context.logical_device(), _texture, nullptr);
	vkFreeMemory(_context.logical_device(), _texture_memory, nullptr);
}

void Texture::copy_buffer_to_image(CommandPool& cp, VkBuffer buffer, uint32_t width,
								   uint32_t height) {
	VkCommandBuffer command_buffer = cp.create();
	cp.begin(command_buffer);

	VkBufferImageCopy region{};
	region.bufferOffset = 0;
	region.bufferRowLength = 0;
	region.bufferImageHeight = 0;

	region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	region.imageSubresource.mipLevel = 0;
	region.imageSubresource.baseArrayLayer = 0;
	region.imageSubresource.layerCount = 1;

	region.imageOffset = {0, 0, 0};
	region.imageExtent = {width, height, 1};

	vkCmdCopyBufferToImage(command_buffer, buffer, _texture, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
						   1, &region);

	cp.submit(command_buffer);
	cp.free(command_buffer);
}

void Texture::create_image(CommandPool& cp, uint32_t width, uint32_t height, VkImageTiling tiling,
						   VkImageUsageFlags usage, VkMemoryPropertyFlags properties) {
	VkImageCreateInfo imageInfo{};
	imageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
	imageInfo.imageType = VK_IMAGE_TYPE_2D;
	imageInfo.extent.width = static_cast<uint32_t>(width);
	imageInfo.extent.height = static_cast<uint32_t>(height);
	imageInfo.extent.depth = 1;
	imageInfo.mipLevels = 1;
	imageInfo.arrayLayers = 1;

	imageInfo.format = _format;

	imageInfo.tiling = tiling;	// or VK_IMAGE_TILING_LINEAR:

	imageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;  // VK_IMAGE_LAYOUT_PREINITIALIZED

	imageInfo.usage = usage;

	imageInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

	imageInfo.samples = VK_SAMPLE_COUNT_1_BIT;
	imageInfo.flags = 0;  // Optional

	if (vkCreateImage(_context.logical_device(), &imageInfo, nullptr, &_texture) != VK_SUCCESS) {
		throw std::runtime_error("failed to create image!");
	}

	VkMemoryRequirements memRequirements;
	vkGetImageMemoryRequirements(_context.logical_device(), _texture, &memRequirements);
	VkMemoryAllocateInfo allocInfo{};
	allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
	allocInfo.allocationSize = memRequirements.size;
	allocInfo.memoryTypeIndex = Buffer::find_memory_type(
		_context.physical_device(), memRequirements.memoryTypeBits, properties);
	if (vkAllocateMemory(_context.logical_device(), &allocInfo, nullptr, &_texture_memory) !=
		VK_SUCCESS) {
		throw std::runtime_error("failed to allocate image memory!");
	}

	vkBindImageMemory(_context.logical_device(), _texture, _texture_memory, 0);
}

void Texture::create_image_view(VkImageAspectFlagBits aspect_mask) {
	VkImageViewCreateInfo viewInfo{};
	viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
	viewInfo.image = _texture;
	viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
	viewInfo.format = _format;
	viewInfo.subresourceRange.aspectMask = aspect_mask;
	viewInfo.subresourceRange.baseMipLevel = 0;
	viewInfo.subresourceRange.levelCount = 1;
	viewInfo.subresourceRange.baseArrayLayer = 0;
	viewInfo.subresourceRange.layerCount = 1;

	if (vkCreateImageView(_context.logical_device(), &viewInfo, nullptr, &_texture_view) !=
		VK_SUCCESS) {
		throw std::runtime_error("failed to create texture image view!");
	}
}
