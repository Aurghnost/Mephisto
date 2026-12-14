#include "mephisto/mesh/vertex.hpp"

using namespace mephisto;

vulkan::Vertex::Vertex() {}
vulkan::Vertex::Vertex(math::Vector<3> pos, math::Vector<3> color, math::Vector<2> tex_coord)
	: _pos(pos), _color(color), _tex_coord(tex_coord) {}

vulkan::Vertex::~Vertex() {}
