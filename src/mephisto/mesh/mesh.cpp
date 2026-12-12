#include <mephisto/mesh/mesh.hpp>

using namespace mephisto;
using namespace vulkan;

Mesh::Mesh(const char* filename) {}

Mesh::~Mesh() {}

void Mesh::add_vertex(Vertex v) { _vertices.push_back(v); }

void Mesh::add_indice(uint16_t i) { _indices.push_back(i); }

std::vector<Vertex> Mesh::get_vertices() { return _vertices; }

std::vector<uint16_t> Mesh::get_indices() { return _indices; }

MeshBuffer::MeshBuffer(Context& context, VkCommandPool cp, Mesh& mesh)
	: _context(context),
	  _vertices_size(mesh.get_vertices().size()),
	  _indices_size(mesh.get_indices().size()),
	  _vbo(Buffer::from<Vertex>(context, cp, mesh.get_vertices(),
								VK_BUFFER_USAGE_VERTEX_BUFFER_BIT)),
	  _ibo(Buffer::from<uint16_t>(context, cp, mesh.get_indices(),
								  VK_BUFFER_USAGE_INDEX_BUFFER_BIT)) {}
MeshBuffer::~MeshBuffer() {}

VkBuffer MeshBuffer::vbo() { return _vbo.buffer(); }
VkBuffer MeshBuffer::ibo() { return _ibo.buffer(); }

std::size_t MeshBuffer::indices_size() const { return _indices_size; }
std::size_t MeshBuffer::vertices_size() const { return _vertices_size; }
