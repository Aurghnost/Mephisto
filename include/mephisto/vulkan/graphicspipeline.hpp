#pragma once
#ifndef _MEPHISTO_GRAPHICS_PIPELINE_HPP_INCLUDED
#define _MEPHISTO_GRAPHICS_PIPELINE_HPP_INCLUDED

#include <vulkan/vulkan.h>

#include <fstream>
#include <mephisto/mesh/vertex.hpp>
#include <mephisto/vulkan/context.hpp>
#include <stdexcept>
#include <vector>

std::vector<char> read_file(const std::string& filename) {
	std::ifstream file(filename, std::ios::ate | std::ios::binary);
	if (!file.is_open()) {
		throw std::runtime_error("Failed to open file !");
	}

	size_t file_size = (size_t)file.tellg();
	std::vector<char> buffer(file_size);
	file.seekg(0);
	file.read(buffer.data(), file_size);
	file.close();
	return buffer;
}

namespace mephisto {
namespace vulkan {
class GraphicsPipeline {
   public:
	GraphicsPipeline(Context* vk_context, const std::string& vert_filename,
					 const std::string& frag_filename);
	~GraphicsPipeline();

	void destroy(Context* vk_context) {
		vkDestroyPipeline(vk_context->logical_device(), _graphics_pipeline, nullptr);
		vkDestroyPipelineLayout(vk_context->logical_device(), _pipeline_layout, nullptr);
	}

	VkPipelineLayout layout() { return _pipeline_layout; }

	VkPipeline pipeline() { return _graphics_pipeline; }

   private:
	VkShaderModule create_shader_module(Context* vk_context, const std::vector<char>& code);

	VkPipelineLayout _pipeline_layout;
	VkPipeline _graphics_pipeline;
};
}  // namespace vulkan
}  // namespace mephisto

#endif
