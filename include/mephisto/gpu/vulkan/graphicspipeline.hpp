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
#include "mephisto/gpu/vulkan/config.hpp"
#include "mephisto/gpu/vulkan/texture.hpp"
#include "mephisto/math/matrix.hpp"

namespace mephisto {
namespace vulkan {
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

	VkDescriptorPool pool() { return _descriptor_pool; }
	VkSampler sampler() { return _texture_sampler; }
	VkDescriptorSetLayout descriptors_layout() { return _descriptor_set_layout; }

   private:
	void create_descriptor_set_layout();
	void create_descriptor_pool();

	void create_pipeline_layout();
	void create_pipeline(VkFormat color_format, VkFormat depth_format, VkFormat stencil_format,
						 std::vector<char> vert_shader_code, std::vector<char> frag_shader_code);

	void create_image_sampler();

	Context& _context;
	VkShaderModule create_shader_module(const std::vector<char>& code);

	VkDescriptorSetLayout _descriptor_set_layout;
	VkPipelineLayout _pipeline_layout;	//! GraphicsPipeline Layout
	VkPipeline _graphics_pipeline;		//! GPU Graphics Pipeline

	VkDescriptorPool _descriptor_pool;	//! Descriptors memory pool for allocation

	VkSampler _texture_sampler;
};
}  // namespace vulkan
}  // namespace mephisto

#endif
