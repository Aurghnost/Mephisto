#ifndef _MEPHISTO_GPU_VULKAN_UTILS_H_INCLUDED
#define _MEPHISTO_GPU_VULKAN_UTILS_H_INCLUDED

#include <vulkan/vulkan.h>

#include "mephisto/gpu/vulkan/commandpool.hpp"

namespace mephisto {
namespace vulkan {
/**
 * GPU synchronized transition from a image layout to another.
 * Useful to switch from different resource types in a rendering process.
 */
void transition_image_layout(CommandPool& cp, VkImage image, VkImageAspectFlagBits aspect_mask,
							 VkImageLayout oldLayout, VkImageLayout newLayout,
							 VkAccessFlags src_access_mask, VkAccessFlags dst_access_mask,
							 VkPipelineStageFlags src_stage, VkPipelineStageFlags dst_stage);
}
}  // namespace mephisto

#endif
