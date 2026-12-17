#include <chrono>

#include "mephisto/builtins/systems/meshrenderer.hpp"
#include "mephisto/builtins/systems/window.hpp"
#include "mephisto/core/ecs/pipeline.hpp"
#include "mephisto/core/ecs/world.hpp"
#include "mephisto/gpu/vulkan/graphicspipeline.hpp"
#include "mephisto/gpu/vulkan/texture.hpp"
#include "mephisto/mesh/mesh.hpp"

using namespace mephisto;
// A simple quad mesh with two triangle
Mesh quad_mesh() {
	Mesh m;
	m.add_vertex(Vertex({-0.5, -0.5, 0.0}, {0.0, 0.0, 1.0}, {1.f, 0.f}));
	m.add_vertex(Vertex({0.5, -0.5, 0.0}, {1.0, 0.0, 0.0}, {0.f, 0.f}));
	m.add_vertex(Vertex({0.5, 0.5, 0.0}, {0.0, 1.0, 0.0}, {0.f, 1.f}));
	m.add_vertex(Vertex({-0.5, 0.5, 0.0}, {1.0, 1.0, 1.0}, {1.f, 1.f}));

	m.add_indice(0);
	m.add_indice(1);
	m.add_indice(2);
	m.add_indice(2);
	m.add_indice(3);
	m.add_indice(0);
	return m;
}

enum Stages {
	Devices,  //! Holds systems handling game-external devices (e.g. external inputs)
	Update,	  //! Holds systems handling game-internal logic
	Render,	  //! Holds systems related to rendering
	SIZEOF
};

class Rotater : public ecs::System {
   public:
	Rotater(ecs::Query query) : ecs::System(query) {}
	~Rotater() {}

	void run(ecs::World& world) {
		static auto start_time = std::chrono::high_resolution_clock::now();
		auto current_time = std::chrono::high_resolution_clock::now();
		float time =
			std::chrono::duration<float, std::chrono::seconds::period>(current_time - start_time)
				.count();

		query().foreach<Transform>(world, [&](Transform* t) {
			t->orientation = Quaternion::rotation_z(time * math::rad(90.f));
		});
	}
};

int main(int argc, char* argv[]) {
	// Context and graphics pipeline are global resources
	vulkan::Context context;
	vulkan::CommandPool transient_command_pool(context, VK_COMMAND_POOL_CREATE_TRANSIENT_BIT);

	// A Mesh is a global resource, allowing it to be associated to multiple entities
	Mesh quad = quad_mesh();
	vulkan::MeshBuffer mb(context, transient_command_pool, quad);

	vulkan::Texture texture(context, transient_command_pool, Image("data/textures/diffuse.bmp"));

	// ECS
	ecs::World world(1000, 5);

	// ECS Systems pipeline
	ecs::Pipeline pl(Stages::SIZEOF);
	pl.add<WindowSystem>(Stages::Devices, world.query<VulkanWindow>());

	// Window is treated as an ECS entity to get handled by an ECS system
	// default parameters are : Not resizable and not centered
	ecs::Entity graphical_win = world.entity().add<VulkanWindow>(
		640, 480, "Vulkan Window Demo",
		VulkanWindow::Flags::Resizable | VulkanWindow::Flags::Centered, context,
		transient_command_pool);

	// Initializing a vulkan-based mesh renderer system
	VulkanWindow& window = graphical_win.get<VulkanWindow>();

	vulkan::GraphicsPipeline pipeline(
		context,
		window.swapchain().surface_format(),		 // window surface format
		window.swapchain().depth_buffer().format(),	 // depth buffer format
		VK_FORMAT_UNDEFINED,						 // stencil buffer format
		"build/shaders/test.vert.spv", "build/shaders/test.frag.spv");

	Camera camera(math::rad(45.0f), window.aspect_ratio(), 0.1f);
	camera.set_position(math::Vector<3>{0.0f, 1.0f, 2.f});
	camera.look_at(math::Vector<3>{0.f, 0.f, -1.f});

	pl.add<MeshRenderer>(Stages::Render, world.query<Renderer, Transform>(), context, window,
						 camera);
	pl.add<Rotater>(Stages::Update, world.query<Transform>());

	// Adding rendered entities
	world.entity()
		.add<Transform>(Vector<3>{0.5f, 0.0f, -1.f})
		.add<Renderer>(context, &mb, &texture, &pipeline);

	world.entity()
		.add<Transform>(Vector<3>{-0.5f, 0.f, -2.f})
		.add<Renderer>(context, &mb, &texture, &pipeline);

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
