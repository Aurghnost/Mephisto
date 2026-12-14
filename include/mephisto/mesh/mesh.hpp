#pragma once
#ifndef _MEPHISTO_MESH_HPP_INCLUDED
#define _MEPHISTO_MESH_HPP_INCLUDED

#include <stdexcept>
#include <vector>

extern "C" {
#include <string.h>
#include <vulkan/vulkan.h>
}

#include <mephisto/gpu/vulkan/buffer.hpp>
#include <mephisto/gpu/vulkan/commandpool.hpp>
#include <mephisto/gpu/vulkan/context.hpp>
#include <mephisto/mesh/vertex.hpp>

namespace mephisto {
using namespace vulkan;
class Mesh {
   public:
	Mesh() = default;

	// TODO:
	//! Load a mesh from a filename
	Mesh(const char* filename);
	~Mesh();

	std::size_t indices_size() const;
	std::size_t vertices_size() const;
	std::vector<Vertex> get_vertices();
	std::vector<uint16_t> get_indices();

	//! Add a vertex to the mesh vertices buffer
	void add_vertex(Vertex v);

	//! Add an indice to the mesh index buffer
	void add_indice(uint16_t i);

   private:
	std::vector<Vertex> _vertices;
	// uint16_t si on a que 65536 vertices uniques
	// vkCmdBindIndexBuffer à changer en conséquence dans le renderer
	std::vector<uint16_t> _indices;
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
	MeshBuffer(Context& context, CommandPool& cp, Mesh& mesh);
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
