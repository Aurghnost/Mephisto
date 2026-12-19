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
struct Vertex {
   public:
	Vertex();
	~Vertex();
	Vertex(math::Vector<3> pos, math::Vector<3> color, math::Vector<2> tex_coord);

	bool operator==(const Vertex& other) const {
		return position == other.position && color == other.color && uv == other.uv;
	}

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
		attribute_desc[0].offset = offsetof(Vertex, position);
		attribute_desc[1].binding = 0;
		attribute_desc[1].location = 1;
		attribute_desc[1].format = VK_FORMAT_R32G32B32_SFLOAT;
		attribute_desc[1].offset = offsetof(Vertex, color);
		attribute_desc[2].binding = 0;
		attribute_desc[2].location = 2;
		attribute_desc[2].format = VK_FORMAT_R32G32_SFLOAT;
		attribute_desc[2].offset = offsetof(Vertex, uv);
		return attribute_desc;
	}

	math::Vector<3> position;
	math::Vector<3> color;
	math::Vector<2> uv;

	// Référentiel tangentiel :
	math::Vector<3> normal;
	math::Vector<3> tangent;
	math::Vector<3> bitangent;
};
}  // namespace vulkan
}  // namespace mephisto

template <>
struct std::hash<mephisto::vulkan::Vertex> {
	std::size_t operator()(const mephisto::vulkan::Vertex& vert) const noexcept {
		std::size_t seed = 0;
        auto combine = [&seed](std::size_t h) {
            seed ^= h + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        };
		std::hash<mephisto::math::Vector<3>> hasher_v3{};
		std::hash<mephisto::math::Vector<2>> hasher_v2{};
		combine(hasher_v3(vert.position));
		combine(hasher_v3(vert.color));
		combine(hasher_v2(vert.uv));
		return seed;
	}
};
#endif
