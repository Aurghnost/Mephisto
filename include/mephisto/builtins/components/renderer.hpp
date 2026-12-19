
#ifndef _MEPHISTO_BUILTINS_COMPONENTS_RENDERER_H_INCLUDED
#define _MEPHISTO_BUILTINS_COMPONENTS_RENDERER_H_INCLUDED

#include "mephisto/gpu/vulkan/config.hpp"
#include "mephisto/gpu/vulkan/graphicspipeline.hpp"
#include "mephisto/gpu/vulkan/texture.hpp"
#include "mephisto/mesh/mesh.hpp"

namespace mephisto {
using namespace vulkan;

struct UniformBufferObject {};

/**
 * Renderer component allowing an entity to be displayed. Needs:
 * - Vulkan Context : necessarily to operates with Vulkan
 * - a 3D model : mesh & texture registered in GPU
 * - a graphics pipeline : specifies the used shaders
 */
class Renderer {
   private:
	Context& _context;

	std::array<VkDescriptorSet, MAX_FRAMES_IN_FLIGHT> _descriptors_set;

	/**
	 * Uniform buffer is set for every frame of the swapchain.
	 * It allows to send entity data to the graphics pipeline shaders.
	 */
	std::array<void*, MAX_FRAMES_IN_FLIGHT> _uniform_buffers_mapped;
	std::array<Buffer, MAX_FRAMES_IN_FLIGHT> _uniform_buffers;

	Texture* _texture;	//! Mesh texture
   public:
	Renderer(Context& context, MeshBuffer* meshbuffer, Texture* texture,
			 GraphicsPipeline* graphicspipeline)
		: _context(context),
		  _uniform_buffers(
			  create_uniform_buffers(std::make_index_sequence<MAX_FRAMES_IN_FLIGHT>{})),
		  _texture(texture),
		  pipeline(graphicspipeline),
		  meshbuffer(meshbuffer) {
		for (unsigned i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
			_uniform_buffers[i].maps_to(&_uniform_buffers_mapped[i]);
		}
		create_descriptor_sets();
		update_descriptor_sets();
	}

	~Renderer() {}

	GraphicsPipeline* pipeline;	 //! Used graphics pipeline to render (shader/texture sampler/...)
	MeshBuffer* meshbuffer;		 //! Vulkan buffer holding a mesh representation

	//! Updates the buffer for a given frame
	void update_uniform_buffer(struct UniformBufferObject ubo);

	VkDescriptorSet& descriptors_set(uint32_t current_frame) {
		return _descriptors_set[current_frame];
	}

   private:
	void create_descriptor_sets();
	void update_descriptor_sets();
	//! Create and initialize the uniform buffer
	template <std::size_t... I>
	std::array<Buffer, MAX_FRAMES_IN_FLIGHT> create_uniform_buffers(std::index_sequence<I...>) {
		return {(
			static_cast<void>(I),
			Buffer(_context, sizeof(UniformBufferObject), VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
				   VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT))...};
	}
};
}  // namespace mephisto

#endif
