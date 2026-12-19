#pragma once
#ifndef _MEPHISTO_MESH_HPP_INCLUDED
#define _MEPHISTO_MESH_HPP_INCLUDED

#include <stdexcept>
#include <vector>
#include <unordered_map>
#include <initializer_list>

extern "C" {
#include <string.h>
#include <vulkan/vulkan.h>
}

#include <mephisto/gpu/vulkan/buffer.hpp>
#include <mephisto/gpu/vulkan/commandpool.hpp>
#include <mephisto/gpu/vulkan/context.hpp>
#include <mephisto/mesh/vertex.hpp>
#include "mephisto/model/material.hpp"

namespace mephisto {
using namespace vulkan;
class Mesh {
   public:
	using Indice = uint16_t;
	Mesh() = default;

	// TODO:
	//! Load a mesh from a filename
	Mesh(const char* filename);
	~Mesh();

	const std::vector<Vertex> get_vertices() const;
	const std::vector<Indice> get_indices() const;

	//! Adds a vertex to the mesh vertices buffer
	/**
	 * @returns the vertex indice
	 */
	Indice add_vertex(Vertex v);

	//! Adds an indice to the mesh index buffer
	void add_indice(Indice i);

	//! Adds a face to the mesh given it's vertex indices
	void add_face(std::initializer_list<Indice> l);

   private:
	std::vector<Vertex> _vertices;
	// uint16_t si on a que 65536 vertices uniques
	// vkCmdBindIndexBuffer à changer en conséquence dans le renderer
	std::vector<Indice> _indices;

	std::unordered_map<Vertex, Indice> _vertices_indices;
};
}  // namespace mephisto

namespace mephisto {
namespace vulkan {
/**
 * Mesh GPU storage.
 *
 * @warning the buffer data is not synchronized with the construction argument mesh.
 * Modifications on the mesh after the buffer is constructed are ineffectives on the buffer data
 * without manual udpdate
 */
class MeshBuffer {
   public:
	MeshBuffer(Context& context, CommandPool& cp, const Mesh& mesh);
	~MeshBuffer();

	/**
	 * @returns the Vertex Buffer Object of the mesh
	 */
	VkBuffer vbo();

	/**
	 * @returns the Index Buffer Object of the mesh
	 */
	VkBuffer ibo();

	std::size_t indices_size() const;
	std::size_t vertices_size() const;

	// TODO:
	void update(Mesh& mesh);

   private:
	Context& _context;
	std::size_t _vertices_size;
	std::size_t _indices_size;
	Buffer _vbo;
	Buffer _ibo;
};
}  // namespace vulkan
}  // namespace mephisto

#endif
