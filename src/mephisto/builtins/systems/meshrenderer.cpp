#include <cassert>
#include <mephisto/builtins/systems/meshrenderer.hpp>

#include "mephisto/builtins/components/renderer.hpp"
#include "mephisto/builtins/components/transform.hpp"
#include "mephisto/gpu/vulkan/swapchain.hpp"
#include "mephisto/gpu/vulkan/utils.hpp"

using namespace mephisto;
using namespace vulkan;

MeshRenderer::MeshRenderer(ecs::Query query, Context& context, VulkanWindow& window, Camera& camera)
	: ecs::System(query),
	  _context(context),
	  _window(window),
	  _camera(camera),
	  _command_pool(context, VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT) {
	current_frame = 0;

	create_synchronization_objects();

	submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
	waitStages[0] = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;

	submitInfo.waitSemaphoreCount = 1;
	submitInfo.signalSemaphoreCount = 1;
	submitInfo.commandBufferCount = 1;

	submitInfo.pWaitDstStageMask = waitStages;

	_command_pool.create<MAX_FRAMES_IN_FLIGHT>(command_buffers);
}

MeshRenderer::~MeshRenderer() {
	_command_pool.free<MAX_FRAMES_IN_FLIGHT>(command_buffers);
	for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
		vkDestroySemaphore(_context.logical_device(), sync.semaphores_image_available[i], nullptr);
		vkDestroySemaphore(_context.logical_device(), sync.semaphores_render_finished[i], nullptr);
		vkDestroyFence(_context.logical_device(), sync.fences_in_flight[i], nullptr);
	}
}

void MeshRenderer::create_synchronization_objects() {
	VkSemaphoreCreateInfo semaphoreInfo{};
	semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
	VkFenceCreateInfo fenceInfo{};
	fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
	fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

	for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
		if (vkCreateSemaphore(_context.logical_device(), &semaphoreInfo, nullptr,
							  &sync.semaphores_image_available[i]) != VK_SUCCESS) {
			throw std::runtime_error("Failed to create image available semaphore for a frame !");
		}

		if (vkCreateSemaphore(_context.logical_device(), &semaphoreInfo, nullptr,
							  &sync.semaphores_render_finished[i]) != VK_SUCCESS) {
			throw std::runtime_error("Failed to create render finished semaphore for a frame !");
		}
		if (vkCreateFence(_context.logical_device(), &fenceInfo, nullptr,
						  &sync.fences_in_flight[i]) != VK_SUCCESS) {
			throw std::runtime_error("Failed to create in flight fence for a frame !");
		}
	}
}

VkResult MeshRenderer::submit(VkCommandBuffer* cb, VkSemaphore sem) {
	VkSubmitInfo submitInfo{};
	submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;

	VkSemaphore waitSemaphores[] = {sync.semaphores_image_available[current_frame]};
	VkPipelineStageFlags waitStages[] = {VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT};
	submitInfo.waitSemaphoreCount = 1;
	submitInfo.pWaitSemaphores = waitSemaphores;
	submitInfo.pWaitDstStageMask = waitStages;
	submitInfo.commandBufferCount = 1;
	submitInfo.pCommandBuffers = cb;

	VkSemaphore signalSemaphores[] = {sem};
	submitInfo.signalSemaphoreCount = 1;
	submitInfo.pSignalSemaphores = signalSemaphores;

	return vkQueueSubmit(_context.graphics_queue(), 1, &submitInfo,
						 sync.fences_in_flight[current_frame]);
}

void MeshRenderer::run(ecs::World& world) {
	Swapchain& swapchain = _window.swapchain();

	vkWaitForFences(_context.logical_device(), 1, &sync.fences_in_flight[current_frame], VK_TRUE,
					UINT64_MAX);

	uint32_t imageIndex;
	if (!swapchain.acquire_image(sync.semaphores_image_available[current_frame], &imageIndex,
								 _window.surface())) {
		return;
	}

	VkCommandBuffer command_buffer = command_buffers[current_frame];

	vkResetFences(_context.logical_device(), 1,
				  &sync.fences_in_flight[current_frame]);  // pour prochaine appel à waitforfences

	vkResetCommandBuffer(command_buffer, 0);

	_command_pool.begin(command_buffer);

	// Transition the image layout for rendering
	transition_image_layout(_command_pool, swapchain.image(imageIndex), VK_IMAGE_ASPECT_COLOR_BIT,
							VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, 0,
							VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
							VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
							VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT);

	// Set up the color attachment
	VkClearValue clear_color = {.color = {.float32 = {0.0f, 0.0f, 0.0f, 1.0f}}};
	VkClearValue clear_depth = {.depthStencil = {.depth = 1.f, .stencil = 0}};

	VkRenderingAttachmentInfo attachmentInfo = {};
	attachmentInfo.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
	attachmentInfo.imageView = swapchain.image_view(imageIndex);
	attachmentInfo.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
	attachmentInfo.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
	attachmentInfo.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
	attachmentInfo.clearValue = clear_color;

	VkRenderingAttachmentInfo depthAttachmentInfo = {};
	depthAttachmentInfo.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
	depthAttachmentInfo.imageView = swapchain.depth_buffer().view(),
	depthAttachmentInfo.imageLayout = VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL;
	depthAttachmentInfo.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
	depthAttachmentInfo.storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
	depthAttachmentInfo.clearValue = clear_depth;

	// Set up the rendering info
	VkRenderingInfo renderingInfo{};
	renderingInfo.sType = VK_STRUCTURE_TYPE_RENDERING_INFO;
	renderingInfo.renderArea.offset = {0, 0};
	renderingInfo.renderArea.extent = swapchain.extent();
	renderingInfo.layerCount = 1;
	renderingInfo.colorAttachmentCount = 1;
	renderingInfo.pColorAttachments = &attachmentInfo;
	renderingInfo.pDepthAttachment = &depthAttachmentInfo;

	// Begin rendering
	vkCmdBeginRendering(command_buffer, &renderingInfo);

	VkViewport viewport{};
	viewport.x = 0.0f;
	viewport.y = 0.0f;
	viewport.width = static_cast<float>(swapchain.extent().width);
	viewport.height = static_cast<float>(swapchain.extent().height);
	viewport.minDepth = 0.0f;
	viewport.maxDepth = 1.0f;
	vkCmdSetViewport(command_buffer, 0, 1, &viewport);

	VkRect2D scissor{};
	scissor.offset = {0, 0};
	scissor.extent = swapchain.extent();
	vkCmdSetScissor(command_buffer, 0, 1, &scissor);

	_camera.set_aspect_ratio(_window.aspect_ratio());

	render_world_record(world, command_buffer);

	vkCmdEndRendering(command_buffer);

	transition_image_layout(_command_pool, swapchain.image(imageIndex), VK_IMAGE_ASPECT_COLOR_BIT,
							VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
							VK_IMAGE_LAYOUT_PRESENT_SRC_KHR, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
							0, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
							VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT);

	transition_image_layout(
		_command_pool, swapchain.depth_buffer().image(), VK_IMAGE_ASPECT_DEPTH_BIT,
		VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL,
		VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT, VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT,
		VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT,
		VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT);

	if (vkEndCommandBuffer(command_buffer) != VK_SUCCESS) {
		throw std::runtime_error("Failed to record command buffer !");
	}

	{
		VkResult res = submit(&command_buffer, sync.semaphores_render_finished[current_frame]);
		if (res != VK_SUCCESS) {
			throw std::runtime_error("Failed to submit draw command buffer !");
		}
	}

	_window.present_image(&sync.semaphores_render_finished[current_frame], &imageIndex);

	current_frame = (current_frame + 1) % MAX_FRAMES_IN_FLIGHT;
}

void MeshRenderer::render_world_record(ecs::World& world, VkCommandBuffer command_buffer) {
	// TODO: camera should be set only once for each pipeline
	// each camera can run a render view so this should run for each camera
	// If it's sure we have only one camera, view should be set once per pipeline
	//
	// TODO:
	// for optimization purposes, it's very important to group entities by pipeline,
	// because pipeline switch has high cost.
	// Grouping by Mesh is nice too.
	// More generally, one wants to group entities by their renderer component
	std::unordered_set<GraphicsPipeline*>
		encountered_pipelines;	// would be useless if entities were guaranteed to be grouped
	query().foreach<Transform, Renderer>(world, [&](Transform* t, Renderer* r) {
		vkCmdBindPipeline(command_buffer, VK_PIPELINE_BIND_POINT_GRAPHICS, r->pipeline->pipeline());
		uint32_t size = 64;
		if (!encountered_pipelines.contains(r->pipeline)) {
			uint32_t offset = 64;
			vkCmdPushConstants(command_buffer, r->pipeline->layout(), VK_SHADER_STAGE_VERTEX_BIT,
							   offset, size, _camera.view());
			encountered_pipelines.insert(r->pipeline);
		}

		math::Matrix<4> model =
			math::rotation(t->orientation) * math::translation(t->position) * math::scale(t->scale);

		uint32_t offset = 0;
		vkCmdPushConstants(command_buffer, r->pipeline->layout(), VK_SHADER_STAGE_VERTEX_BIT,
						   offset, size, model);
		record_command_buffer(command_buffer, *(r->meshbuffer), *(r->pipeline));
	});
}

void MeshRenderer::record_command_buffer(VkCommandBuffer command_buffer, MeshBuffer& m,
										 GraphicsPipeline& pipeline) {
	VkBuffer vertexBuffers[] = {m.vbo()};
	VkDeviceSize offsets[] = {0};
	vkCmdBindVertexBuffers(command_buffer, 0, 1, vertexBuffers, offsets);
	vkCmdBindIndexBuffer(command_buffer, m.ibo(), 0, VK_INDEX_TYPE_UINT16);

	vkCmdBindDescriptorSets(command_buffer, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline.layout(), 0,
							1, &pipeline.descriptors_set(current_frame), 0, nullptr);

	// on peut faire facilement de l'instancing en modifiant la commande ci-dessous :
	vkCmdDrawIndexed(command_buffer, static_cast<uint32_t>(m.indices_size()), 1, 0, 0, 0);
	// vkCmdDraw(command_buffer, static_cast<uint32_t>(m->vertices_size()), 1, 0, 0); //
	// vertices.size() vertices to draw, 1 instance to render, offset of first vertex, offset of
	// first instance
}
