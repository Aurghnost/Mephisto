#include "mephisto/gpu/vulkan/texture.hpp"
using namespace mephisto;
using namespace vulkan;

Texture::Texture(Context& context, CommandPool& cp, Image img) : _context(context) {
	Buffer staging =
		Buffer(context, img.size(), VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
			   VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

	staging.fill(img.data());

	_format = VK_FORMAT_R8G8B8A8_SRGB;

	create_image(cp, img.width(), img.height(), VK_IMAGE_TILING_OPTIMAL,
				 VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
				 VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

	transition_image_layout(cp, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
	copy_buffer_to_image(cp, staging.buffer(), img.width(), img.height());
	transition_image_layout(cp, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
							VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
}

Texture::~Texture() {
	vkDestroyImage(_context.logical_device(), _texture, nullptr);
	vkFreeMemory(_context.logical_device(), _texture_memory, nullptr);
}

void Texture::transition_image_layout(CommandPool& cp, VkImageLayout oldLayout,
									  VkImageLayout newLayout) {
	VkCommandBuffer command_buffer = cp.create();
	cp.begin(command_buffer);

	VkImageMemoryBarrier barrier{};
	barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
	barrier.oldLayout = oldLayout;
	barrier.newLayout = newLayout;
	barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;

	barrier.image = _texture;
	barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	barrier.subresourceRange.baseMipLevel = 0;
	barrier.subresourceRange.levelCount = 1;
	barrier.subresourceRange.baseArrayLayer = 0;
	barrier.subresourceRange.layerCount = 1;

	VkPipelineStageFlags source_stage;
	VkPipelineStageFlags destination_stage;

	if (oldLayout == VK_IMAGE_LAYOUT_UNDEFINED &&
		newLayout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL) {
		barrier.srcAccessMask = 0;
		barrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;

		source_stage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
		destination_stage = VK_PIPELINE_STAGE_TRANSFER_BIT;
	} else if (oldLayout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL &&
			   newLayout == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL) {
		barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
		barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
		source_stage = VK_PIPELINE_STAGE_TRANSFER_BIT;
		destination_stage = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
	} else {
		throw std::invalid_argument("unsupported layout transition!");
	}

	vkCmdPipelineBarrier(command_buffer, source_stage, destination_stage, 0, 0, nullptr, 0, nullptr,
						 1, &barrier);

	cp.submit(command_buffer);
	cp.free(command_buffer);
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
