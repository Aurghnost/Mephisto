#pragma once
#ifndef _MEPHISTO_QUEUEFAMILY_HPP_INCLUDED
#define _MEPHISTO_QUEUEFAMILY_HPP_INCLUDED

#include <vulkan/vulkan.h>

#include <optional>
#include <vector>

namespace mephisto {
namespace vulkan {
struct QueueFamilyIndices {
	std::optional<uint32_t> graphicsFamily;
	std::optional<uint32_t> presentFamily;
	bool is_complete() { return graphicsFamily.has_value() && presentFamily.has_value(); }
};

QueueFamilyIndices find_queue_families(VkPhysicalDevice device, VkSurfaceKHR surface);
}  // namespace vulkan
}  // namespace mephisto
#endif
