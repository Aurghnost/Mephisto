#include "mephisto/ecs/system.hpp"
#include "mephisto/ecs/world.hpp"

#include "mephisto/window/vulkanwindow.hpp"
#include "mephisto/window/system.hpp"

using namespace mephisto;
using namespace ecs;
enum Stages {
	Devices,
	Update,
	SIZEOF
};

int main(int argc, char *argv[]) {
	vulkan::Context context;

	World world(1000, 5);
	Pipeline pl(Stages::SIZEOF);	

	pl.add<WindowSystem>(Stages::Devices, world.query<VulkanWindow>());
	
	Entity graphical_win = world.entity()
		.add<VulkanWindow>(640, 480, "Demo", VulkanWindow::Flags::None, context);
	
	VulkanWindow& window = graphical_win.get<VulkanWindow>();
	do {
		pl.run(world);	
	} while (!(window.inputevent.type & InputEvent::Closed));

	vkDeviceWaitIdle(context.logical_device());

	return EXIT_SUCCESS;
}
