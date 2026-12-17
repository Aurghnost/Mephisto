#include "mephisto/builtins/components/renderer.hpp"

using namespace mephisto;
using namespace vulkan;

void Renderer::update_uniform_buffer(struct UniformBufferObject ubo) {
	for (unsigned frame = 0; frame < MAX_FRAMES_IN_FLIGHT; frame++) {
		memcpy(_uniform_buffers_mapped[frame], &ubo, sizeof(ubo));
	}
}

void Renderer::create_descriptor_sets() {
	std::vector<VkDescriptorSetLayout> layouts(MAX_FRAMES_IN_FLIGHT,
											   pipeline->descriptors_layout());

	VkDescriptorSetAllocateInfo allocInfo{};
	allocInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
	allocInfo.descriptorPool = pipeline->pool();
	allocInfo.descriptorSetCount = static_cast<uint32_t>(MAX_FRAMES_IN_FLIGHT);
	allocInfo.pSetLayouts = layouts.data();

	if (vkAllocateDescriptorSets(_context.logical_device(), &allocInfo, _descriptors_set.data()) !=
		VK_SUCCESS) {
		throw std::runtime_error("Failed to create descriptors set.");
	}
}

void Renderer::update_descriptor_sets() {
	for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
		VkDescriptorBufferInfo bufferInfo{};
		bufferInfo.buffer = _uniform_buffers.data()[i].buffer();
		bufferInfo.offset = 0;
		bufferInfo.range = VK_WHOLE_SIZE;  // or sizeof(UniformBufferObject)

		VkDescriptorImageInfo imageInfo{};
		imageInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
		imageInfo.imageView = (_texture != nullptr) ? _texture->view() : VK_NULL_HANDLE;
		imageInfo.sampler = pipeline->sampler();

		std::array<VkWriteDescriptorSet, 2> descriptor_writes{};
		descriptor_writes[0].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
		descriptor_writes[0].dstSet = _descriptors_set[i];
		descriptor_writes[0].dstBinding = 0;
		descriptor_writes[0].dstArrayElement = 0;
		descriptor_writes[0].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
		descriptor_writes[0].descriptorCount = 1;

		descriptor_writes[0].pBufferInfo = &bufferInfo;
		descriptor_writes[0].pImageInfo = nullptr;		  // Optional
		descriptor_writes[0].pTexelBufferView = nullptr;  // Optional

		descriptor_writes[1].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
		descriptor_writes[1].dstSet = _descriptors_set[i];
		descriptor_writes[1].dstBinding = 1;
		descriptor_writes[1].dstArrayElement = 0;
		descriptor_writes[1].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
		descriptor_writes[1].descriptorCount = 1;

		descriptor_writes[1].pBufferInfo = nullptr;
		descriptor_writes[1].pImageInfo = &imageInfo;
		descriptor_writes[1].pTexelBufferView = nullptr;

		uint32_t descriptor_writes_size = static_cast<uint32_t>(descriptor_writes.size());

		vkUpdateDescriptorSets(_context.logical_device(), descriptor_writes_size,
							   descriptor_writes.data(), 0, nullptr);
	}
}
