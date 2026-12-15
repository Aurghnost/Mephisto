#include "mephisto/gpu/vulkan/utils.hpp"

using namespace mephisto;
using namespace vulkan;
void mephisto::vulkan::transition_image_layout(
	CommandPool& cp, VkImage image, VkImageAspectFlagBits aspect_mask, VkImageLayout oldLayout,
	VkImageLayout newLayout, VkAccessFlags src_access_mask, VkAccessFlags dst_access_mask,
	VkPipelineStageFlags src_stage, VkPipelineStageFlags dst_stage) {
	VkCommandBuffer command_buffer = cp.create();
	cp.begin(command_buffer);

	VkImageMemoryBarrier barrier{};
	barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
	barrier.oldLayout = oldLayout;
	barrier.newLayout = newLayout;
	barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;

	barrier.image = image;
	barrier.subresourceRange.aspectMask = aspect_mask;
	barrier.subresourceRange.baseMipLevel = 0;
	barrier.subresourceRange.levelCount = 1;
	barrier.subresourceRange.baseArrayLayer = 0;
	barrier.subresourceRange.layerCount = 1;
	barrier.srcAccessMask = src_access_mask;
	barrier.dstAccessMask = dst_access_mask;

	vkCmdPipelineBarrier(command_buffer, src_stage, dst_stage, 0, 0, nullptr, 0, nullptr, 1,
						 &barrier);

	cp.submit(command_buffer);
	cp.free(command_buffer);
}
