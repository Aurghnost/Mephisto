#pragma once
#ifndef _MEPHISTO_GRAPHICS_PIPELINE_HPP_INCLUDED
#define _MEPHISTO_GRAPHICS_PIPELINE_HPP_INCLUDED

#include <vulkan/vulkan.h>

#include <fstream>
#include <mephisto/gpu/vulkan/context.hpp>
#include <mephisto/mesh/vertex.hpp>
#include <stdexcept>
#include <vector>

#include "mephisto/gpu/vulkan/buffer.hpp"
#include "mephisto/gpu/vulkan/texture.hpp"
#include "mephisto/math/matrix.hpp"

namespace mephisto {
namespace vulkan {
struct UniformBufferObject {};
class GraphicsPipeline {
   public:
	GraphicsPipeline(Context& context, VkFormat color_format, VkFormat depth_format,
					 VkFormat stencil_format, const std::string& vert_filename,
					 const std::string& frag_filename);
	GraphicsPipeline(const GraphicsPipeline&) = default;
	GraphicsPipeline(GraphicsPipeline&&) = default;
	~GraphicsPipeline();

	VkDescriptorSetLayout descriptor_set_layout() { return _descriptor_set_layout; }
	VkPipelineLayout layout() { return _pipeline_layout; }

	VkPipeline pipeline() { return _graphics_pipeline; }

	VkDescriptorSet& descriptors_set(uint32_t current_frame) {
		return _descriptors_set[current_frame];
	}

	static constexpr unsigned int MAX_FRAMES_IN_FLIGHT = 2;	 //! N-buffering
															 //
	//! Updates the buffer for a given frame
	void update_uniform_buffer(struct UniformBufferObject ubo);
	void update_texture(Texture& texture);

   private:
	void create_descriptor_set_layout();
	void create_descriptor_pool();
	void create_descriptor_sets();
	void update_descriptor_sets();

	void create_pipeline_layout();
	void create_pipeline(VkFormat color_format, VkFormat depth_format, VkFormat stencil_format,
						 std::vector<char> vert_shader_code, std::vector<char> frag_shader_code);

	//! Create and initialize the uniform buffer
	template <std::size_t... I>
	std::array<Buffer, MAX_FRAMES_IN_FLIGHT> create_uniform_buffers(std::index_sequence<I...>) {
		return {(
			static_cast<void>(I),
			Buffer(_context, sizeof(UniformBufferObject), VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
				   VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT))...};
	}

	void create_image_sampler();

	Context& _context;
	VkShaderModule create_shader_module(const std::vector<char>& code);

	VkDescriptorSetLayout _descriptor_set_layout;
	VkPipelineLayout _pipeline_layout;
	VkPipeline _graphics_pipeline;

	Texture* _texture;

	VkDescriptorPool _descriptor_pool;
	std::array<VkDescriptorSet, MAX_FRAMES_IN_FLIGHT> _descriptors_set;

	std::array<void*, MAX_FRAMES_IN_FLIGHT> _uniform_buffers_mapped;
	std::array<Buffer, MAX_FRAMES_IN_FLIGHT> _uniform_buffers;

	VkSampler _texture_sampler;
};
}  // namespace vulkan
}  // namespace mephisto

#endif
