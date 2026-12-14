
#ifndef _MEPHISTO_BUILTINS_COMPONENTS_RENDERER_H_INCLUDED
#define _MEPHISTO_BUILTINS_COMPONENTS_RENDERER_H_INCLUDED

#include "mephisto/gpu/vulkan/graphicspipeline.hpp"
#include "mephisto/gpu/vulkan/texture.hpp"
#include "mephisto/mesh/mesh.hpp"

namespace mephisto {
using namespace vulkan;

/**
 * Renderer component allowing an entity to be displayed.
 */
struct Renderer {
	Renderer(MeshBuffer* meshbuffer, GraphicsPipeline* pipeline)
		: meshbuffer(meshbuffer), pipeline(pipeline) {}
	MeshBuffer* meshbuffer;		 //! Vulkan buffer holding a mesh representation
	GraphicsPipeline* pipeline;	 //! Pipeline to use to render this mesh
};
}  // namespace mephisto

#endif
