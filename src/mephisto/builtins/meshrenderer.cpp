#include <mephisto/builtins/meshrenderer.hpp>

#include "mephisto/builtins/components/renderer.hpp"
#include "mephisto/builtins/components/transform.hpp"
#include "mephisto/gpu/vulkan/swapchain.hpp"

using namespace mephisto;
using namespace vulkan;

MeshRenderer::MeshRenderer(ecs::Query query, Context& context, VulkanWindow& window)
	: ecs::System(query), _context(context), _window(window) {
	current_frame = 0;

	create_synchronization_objects(_context.logical_device());

	submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
	waitStages[0] = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;

	submitInfo.waitSemaphoreCount = 1;
	submitInfo.signalSemaphoreCount = 1;
	submitInfo.commandBufferCount = 1;

	submitInfo.pWaitDstStageMask = waitStages;

	VkCommandBufferAllocateInfo allocInfo{};
	allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
	allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;	// possibly SECONDARY
	allocInfo.commandPool = context.main_command_pool();
	allocInfo.commandBufferCount = MAX_FRAMES_IN_FLIGHT;
	if (vkAllocateCommandBuffers(_context.logical_device(), &allocInfo, command_buffers.data()) !=
		VK_SUCCESS) {
		throw std::runtime_error("Failed to allocate command buffers !");
	}
}

MeshRenderer::~MeshRenderer() {
	for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
		vkDestroySemaphore(_context.logical_device(), sync.semaphores_image_available[i], nullptr);
		vkDestroySemaphore(_context.logical_device(), sync.semaphores_render_finished[i], nullptr);
		vkDestroyFence(_context.logical_device(), sync.fences_in_flight[i], nullptr);
	}
}

void MeshRenderer::create_synchronization_objects(VkDevice device) {
	VkSemaphoreCreateInfo semaphoreInfo{};
	semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
	VkFenceCreateInfo fenceInfo{};
	fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
	fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

	for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
		if (vkCreateSemaphore(device, &semaphoreInfo, nullptr,
							  &sync.semaphores_image_available[i]) != VK_SUCCESS) {
			throw std::runtime_error("Failed to create image available semaphore for a frame !");
		}

		if (vkCreateSemaphore(device, &semaphoreInfo, nullptr,
							  &sync.semaphores_render_finished[i]) != VK_SUCCESS) {
			throw std::runtime_error("Failed to create render finished semaphore for a frame !");
		}
		if (vkCreateFence(device, &fenceInfo, nullptr, &sync.fences_in_flight[i]) != VK_SUCCESS) {
			throw std::runtime_error("Failed to create in flight fence for a frame !");
		}
	}
}

void MeshRenderer::record_command_buffer(VkCommandBuffer command_buffer, MeshBuffer* m,
										 VkPipeline pipeline) {
	vkCmdBindPipeline(command_buffer, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);

	VkBuffer vertexBuffers[] = {m->vbo()};
	VkDeviceSize offsets[] = {0};
	vkCmdBindVertexBuffers(command_buffer, 0, 1, vertexBuffers, offsets);
	vkCmdBindIndexBuffer(command_buffer, m->ibo(), 0, VK_INDEX_TYPE_UINT16);

	// on peut faire facilement de l'instancing en modifiant la commande ci-dessous :
	vkCmdDrawIndexed(command_buffer, static_cast<uint32_t>(m->indices_size()), 1, 0, 0, 0);
	// vkCmdDraw(command_buffer, static_cast<uint32_t>(m->vertices_size()), 1, 0, 0); //
	// vertices.size() vertices to draw, 1 instance to render, offset of first vertex, offset of
	// first instance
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
	if (!_window.acquire_swapchain_image(sync.semaphores_image_available[current_frame],
										 &imageIndex)) {
		return;
	}

	VkCommandBuffer command_buffer = command_buffers[current_frame];

	vkResetFences(_context.logical_device(), 1,
				  &sync.fences_in_flight[current_frame]);  // pour prochaine appel à waitforfences

	vkResetCommandBuffer(command_buffer, 0);

	VkCommandBufferBeginInfo beginInfo{};
	beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
	beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;	// Optional
	beginInfo.pInheritanceInfo = nullptr;							// Optional

	if (vkBeginCommandBuffer(command_buffer, &beginInfo) != VK_SUCCESS) {
		throw std::runtime_error("failed to begin recording command buffer !");
	}

	VkRenderPassBeginInfo renderPassInfo{};
	renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
	renderPassInfo.renderPass = _context.render_pass();
	renderPassInfo.framebuffer = swapchain.get_framebuffer(imageIndex);

	renderPassInfo.renderArea.offset = {0, 0};
	renderPassInfo.renderArea.extent = swapchain.get_extent();

	VkClearValue clearColor[] = {{.color = {.float32 = {0.0f, 0.0f, 0.0f, 1.0f}}},
								 {.depthStencil = {.depth = 1.0, .stencil = 0}}};
	renderPassInfo.clearValueCount = 1;
	renderPassInfo.pClearValues = clearColor;

	vkCmdBeginRenderPass(command_buffer, &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);

	VkViewport viewport{};
	viewport.x = 0.0f;
	viewport.y = 0.0f;
	viewport.width = static_cast<float>(swapchain.get_extent().width);
	viewport.height = static_cast<float>(swapchain.get_extent().height);
	viewport.minDepth = 0.0f;
	viewport.maxDepth = 1.0f;
	vkCmdSetViewport(command_buffer, 0, 1, &viewport);

	VkRect2D scissor{};
	scissor.offset = {0, 0};
	scissor.extent = swapchain.get_extent();
	vkCmdSetScissor(command_buffer, 0, 1, &scissor);

	query().foreach<Transform, Renderer>(world, [&](Transform* t, Renderer* r) {
		record_command_buffer(command_buffer, r->meshbuffer, r->pipeline->pipeline());
	});

	vkCmdEndRenderPass(command_buffer);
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
