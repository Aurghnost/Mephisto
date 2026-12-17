#pragma once
#ifndef _MEPHISTO_MESHRENDERER_HPP_INCLUDED
#define _MEPHISTO_MESHRENDERER_HPP_INCLUDED

#include <stdint.h>

#include <vector>
extern "C" {
#include <vulkan/vulkan.h>
}

#include <mephisto/builtins/components/renderer.hpp>
#include <mephisto/builtins/components/transform.hpp>
#include <mephisto/gpu/vulkan/context.hpp>
#include <mephisto/mesh/mesh.hpp>

#include "mephisto/builtins/components/camera.hpp"
#include "mephisto/builtins/components/vulkanwindow.hpp"
#include "mephisto/core/ecs/system.hpp"
#include "mephisto/gpu/vulkan/config.hpp"

namespace mephisto {

using namespace vulkan;
class MeshRenderer : public ecs::System {
   public:
	MeshRenderer(ecs::Query query, Context& context, VulkanWindow& window, Camera& camera);
	~MeshRenderer();

	static constexpr unsigned int MAX_FRAMES_IN_FLIGHT = 2;	 //! N-buffering

	//! Run the system on the world
	void run(ecs::World& world);

   private:
	//! Initialize GPU synchronization objects
	void create_synchronization_objects();

	//! Record in a command buffer a mesh drawing command on a graphics pipeline
	void record_command_buffer(VkCommandBuffer command_buffer, MeshBuffer& m,
							   GraphicsPipeline& pipeline);

	//! Submit the commands written in a command buffer to the GPU
	VkResult submit(VkCommandBuffer* cb, VkSemaphore sem);

	void render_world_record(ecs::World& world, VkCommandBuffer command_buffer);

	Context& _context;		//! Vulkan Context
	VulkanWindow& _window;	//! Vulkan-supported window to render on
	Camera& _camera;		//! Camera defining the world view

	uint32_t current_frame;	 //! currently frame of the MAX_FRAMES_IN_FLIGHT frames

	VkSubmitInfo submitInfo;
	VkSemaphore waitSemaphores[1];
	VkPipelineStageFlags waitStages[1];
	VkSemaphore signalSemaphores[1];

	// GPU Synchronization
	struct {
		std::array<VkSemaphore, MAX_FRAMES_IN_FLIGHT> semaphores_image_available;
		std::array<VkSemaphore, MAX_FRAMES_IN_FLIGHT> semaphores_render_finished;
		std::array<VkFence, MAX_FRAMES_IN_FLIGHT> fences_in_flight;
	} sync;

	CommandPool _command_pool;
	std::array<VkCommandBuffer, MAX_FRAMES_IN_FLIGHT>
		command_buffers;  //! Buffer to record drawing commands
};
}  // namespace mephisto

#endif
