#include <mephisto/mesh/mesh.hpp>

using namespace mephisto;
using namespace vulkan;

Mesh::Mesh(const char* filename) {}

Mesh::~Mesh() {}

Mesh::Indice Mesh::add_vertex(Vertex v) { 
	if (_vertices_indices.contains(v)) {
		return _vertices_indices[v];
	}
	_vertices.push_back(v); 
	_vertices_indices[v] = (Mesh::Indice)_vertices.size()-1;
	return (Mesh::Indice)_vertices.size()-1;
}

void Mesh::add_indice(Mesh::Indice i) { _indices.push_back(i); }

const std::vector<Vertex> Mesh::get_vertices() const { return _vertices; }

const std::vector<Mesh::Indice> Mesh::get_indices() const { return _indices; }


void Mesh::add_face(std::initializer_list<Mesh::Indice> l) {
	for (auto i : l) {
		add_indice(i);
	}
}

MeshBuffer::MeshBuffer(Context& context, CommandPool& cp, const Mesh& mesh)
	: _context(context),
	  _vertices_size(mesh.get_vertices().size()),
	  _indices_size(mesh.get_indices().size()),
	  _vbo(Buffer::from<Vertex>(context, cp, mesh.get_vertices(),
								VK_BUFFER_USAGE_VERTEX_BUFFER_BIT)),
	  _ibo(Buffer::from<Mesh::Indice>(context, cp, mesh.get_indices(),
								  VK_BUFFER_USAGE_INDEX_BUFFER_BIT)) {}
MeshBuffer::~MeshBuffer() {}

VkBuffer MeshBuffer::vbo() { return _vbo.buffer(); }
VkBuffer MeshBuffer::ibo() { return _ibo.buffer(); }

std::size_t MeshBuffer::indices_size() const { return _indices_size; }
std::size_t MeshBuffer::vertices_size() const { return _vertices_size; }
