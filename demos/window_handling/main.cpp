#include "mephisto/core/ecs/pipeline.hpp"
#include "mephisto/core/ecs/world.hpp"

#include "mephisto/builtins/systems/window.hpp"
#include "mephisto/builtins/meshrenderer.hpp"
#include "mephisto/gpu/vulkan/graphicspipeline.hpp"
#include "mephisto/mesh/mesh.hpp"

using namespace mephisto;
// A simple quad mesh with two triangle
Mesh quad_mesh() {
	Mesh m;
	m.add_vertex(Vertex(-0.5, -0.5, 0.0, 0.0, 0.0, 1.0));
	m.add_vertex(Vertex(0.5, -0.5, 0.0, 1.0, 0.0, 0.0));
	m.add_vertex(Vertex(0.5, 0.5, 0.0, 0.0, 1.0, 0.0));
	m.add_vertex(Vertex(-0.5, 0.5, 0.0, 1.0, 1.0, 1.0));

	m.add_indice(0);
	m.add_indice(1);
	m.add_indice(2);
	m.add_indice(2);
	m.add_indice(3);
	m.add_indice(0);
	return m;
}

enum Stages {
	Devices, //! Hold systems handling game-external devices (e.g. external inputs)
	Update, //! Hold systems handling game-internal logic
	Render,
	SIZEOF
};

int main(int argc, char *argv[]) {
	// Context and graphics pipeline are global resources
	vulkan::Context context;
	vulkan::GraphicsPipeline test_pipeline(context, "data/vert.spv", "data/frag.spv");

	// A Mesh is a global resource, allowing it to be associated to multiple entities
	Mesh quad = quad_mesh();
	vulkan::MeshBuffer mb(context, context.transient_command_pool(), quad);

	// ECS
	ecs::World world(1000, 5);

	// ECS Systems pipeline
	ecs::Pipeline pl(Stages::SIZEOF);	
	pl.add<WindowSystem>(Stages::Devices, world.query<VulkanWindow>());
	
	// Window is treated as an ECS entity to get handled by an ECS system
	// default parameters are : Not resizable and not centered
	ecs::Entity graphical_win = world.entity()
		.add<VulkanWindow>(640, 480, "Demo", VulkanWindow::Flags::Resizable | VulkanWindow::Flags::Centered, context);

	// Initializing a vulkan-based mesh renderer system
	VulkanWindow& window = graphical_win.get<VulkanWindow>();
	pl.add<MeshRenderer>(Stages::Render, world.query<Renderer, Transform>(), context, window);

	// Adding a test rendered entity
	world.entity()
		.add<Transform>()
		.add<Renderer>(&mb, &test_pipeline);

	// Run the world until the main window get closed
	do {
		pl.run(world);	
	} while (!(window.inputevent.type & InputEvent::Closed));

	// Must ensure the GPU queues and device terminated 
	// to free all resources & memory relative to GPU
	vkQueueWaitIdle(context.graphics_queue());
	vkQueueWaitIdle(context.present_queue());
	vkDeviceWaitIdle(context.logical_device());

	return EXIT_SUCCESS;
}
