#pragma once
#ifndef _MEPHISTO_VULKAN_DESCRIPTORSET_HPP_INCLUDED
#define _MEPHISTO_VULKAN_DESCRIPTORSET_HPP_INCLUDED

namespace mephisto {
namespace vulkan {
class DescriptorSet {
   public:
	DescriptorSet();
	DescriptorSet(DescriptorSet &&) = default;
	DescriptorSet(const DescriptorSet &) = default;
	DescriptorSet &operator=(DescriptorSet &&) = default;
	DescriptorSet &operator=(const DescriptorSet &) = default;
	~DescriptorSet();

   private:
};
}  // namespace vulkan
}  // namespace mephisto

#endif
