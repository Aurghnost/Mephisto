#ifndef _MEPHISTO_GPU_VULKAN_UTILS_H_INCLUDED
#define _MEPHISTO_GPU_VULKAN_UTILS_H_INCLUDED

#include <vulkan/vulkan.h>

#include "mephisto/gpu/vulkan/commandpool.hpp"

namespace mephisto {
namespace vulkan {
void transition_image_layout(CommandPool& cp, VkImage image, VkImageAspectFlagBits aspect_mask,
							 VkImageLayout oldLayout, VkImageLayout newLayout,
							 VkAccessFlags src_access_mask, VkAccessFlags dst_access_mask,
							 VkPipelineStageFlags src_stage, VkPipelineStageFlags dst_stage);
}
}  // namespace mephisto

#endif
