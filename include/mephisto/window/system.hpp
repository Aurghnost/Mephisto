#pragma once
#ifndef _MEPHISTO_WINDOW_HANDLER_HPP_INCLUDED
#define _MEPHISTO_WINDOW_HANDLER_HPP_INCLUDED

#include <mephisto/ecs/system.hpp>
#include <mephisto/ecs/world.hpp>
#include <mephisto/window/vulkanwindow.hpp>

namespace mephisto {
class WindowSystem : public ecs::System {
   public:
	WindowSystem(ecs::Query query) : ecs::System(query) {}
	~WindowSystem() {}

	void run(ecs::World& world) {
		_query.foreach<VulkanWindow>(world, [&](VulkanWindow* win) { win->update_events(); });
	}
};
}  // namespace mephisto

#endif
