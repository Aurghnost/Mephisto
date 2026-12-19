#include "mephisto/mesh/vertex.hpp"

using namespace mephisto;

vulkan::Vertex::Vertex() {}
vulkan::Vertex::Vertex(math::Vector<3> pos, math::Vector<3> color, math::Vector<2> uv)
	: position(pos), color(color), uv(uv) {}

vulkan::Vertex::~Vertex() {}
