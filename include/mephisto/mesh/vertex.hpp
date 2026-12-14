#pragma once
#ifndef _MEPHISTO_MESH_VERTEX_H_INCLUDED
#define _MEPHISTO_MESH_VERTEX_H_INCLUDED

#include <vulkan/vulkan.h>

#include <array>
#include <iostream>
/*
- float : VK_FORMAT_R32_SFLOAT
- vec2  : VK_FORMAT_R32G32_SFLOAT
- vec3  : VK_FORMAT_R32G32B32_SFLOAT
- vec4  : VK_FORMAT_R32G32B32A32_SFLOAT
et pour les entiers : idem mais (U/S)INT au lieu de (S)FLOAT
*/

#include "mephisto/math/vector.hpp"

namespace mephisto {
namespace vulkan {
class Vertex {
   public:
	Vertex();
	~Vertex();
	Vertex(math::Vector<3> pos, math::Vector<3> color, math::Vector<2> tex_coord);

	static VkVertexInputBindingDescription get_binding_description() {
		VkVertexInputBindingDescription binding_desc{};
		binding_desc.binding = 0;
		binding_desc.stride = sizeof(Vertex);
		binding_desc.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
		return binding_desc;
	}

	static std::array<VkVertexInputAttributeDescription, 3> get_attribute_descriptions() {
		std::array<VkVertexInputAttributeDescription, 3> attribute_desc{};

		attribute_desc[0].binding = 0;
		attribute_desc[0].location = 0;
		attribute_desc[0].format = VK_FORMAT_R32G32B32_SFLOAT;
		attribute_desc[0].offset = offsetof(Vertex, _pos);
		attribute_desc[1].binding = 0;
		attribute_desc[1].location = 1;
		attribute_desc[1].format = VK_FORMAT_R32G32B32_SFLOAT;
		attribute_desc[1].offset = offsetof(Vertex, _color);
		attribute_desc[2].binding = 0;
		attribute_desc[2].location = 2;
		attribute_desc[2].format = VK_FORMAT_R32G32_SFLOAT;
		attribute_desc[2].offset = offsetof(Vertex, _tex_coord);
		return attribute_desc;
	}

   private:
	math::Vector<3> _pos;
	math::Vector<3> _color;
	math::Vector<2> _tex_coord;
};
}  // namespace vulkan
}  // namespace mephisto

#endif
