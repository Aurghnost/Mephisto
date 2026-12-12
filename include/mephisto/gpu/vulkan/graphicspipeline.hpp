#pragma once
#ifndef _MEPHISTO_GRAPHICS_PIPELINE_HPP_INCLUDED
#define _MEPHISTO_GRAPHICS_PIPELINE_HPP_INCLUDED

#include <vulkan/vulkan.h>

#include <fstream>
#include <mephisto/gpu/vulkan/context.hpp>
#include <mephisto/mesh/vertex.hpp>
#include <stdexcept>
#include <vector>

namespace mephisto {
namespace vulkan {
class GraphicsPipeline {
   public:
	GraphicsPipeline(Context& context, const std::string& vert_filename,
					 const std::string& frag_filename);
	~GraphicsPipeline();

	VkPipelineLayout layout() { return _pipeline_layout; }

	VkPipeline pipeline() { return _graphics_pipeline; }

   private:
	Context& _context;
	VkShaderModule create_shader_module(const std::vector<char>& code);

	VkPipelineLayout _pipeline_layout;
	VkPipeline _graphics_pipeline;
};
}  // namespace vulkan
}  // namespace mephisto

#endif
