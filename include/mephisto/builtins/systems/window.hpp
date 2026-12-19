#pragma once
#ifndef _MEPHISTO_WINDOW_HANDLER_HPP_INCLUDED
#define _MEPHISTO_WINDOW_HANDLER_HPP_INCLUDED

#include <mephisto/builtins/components/vulkanwindow.hpp>
#include <mephisto/core/ecs/system.hpp>
#include <mephisto/core/ecs/world.hpp>

namespace mephisto {
/**
 * Basic window handler updating all windows events.
 */
class WindowSystem : public ecs::System {
   public:
	WindowSystem(ecs::Query query) : ecs::System(query) {}
	~WindowSystem() {}

	void run(ecs::World& world) {
		query().foreach<VulkanWindow>(world, [&](VulkanWindow* win) { win->update_events(); });
	}
};
}  // namespace mephisto

#endif
