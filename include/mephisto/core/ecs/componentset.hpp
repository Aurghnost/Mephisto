#ifndef _MEPHISTO_ECS_COMPONENTSET_H_INCLUDED
#define _MEPHISTO_ECS_COMPONENTSET_H_INCLUDED

#include "mephisto/core/ecs/component.hpp"
#include "mephisto/core/ecs/types.hpp"

namespace mephisto {
namespace ecs {
/**
 * Represents a set of components in a dense space,
 * allowing to initialize a set just specifying types
 */
class ComponentsSet : public std::bitset<ComponentTag::max> {
   public:
	template <typename... Args>
	ComponentsSet(std::type_identity<Args>...) {
		(set_component<Args>(), ...);
	}

	ComponentsSet(std::initializer_list<ComponentTag> l) : std::bitset<ComponentTag::max>() {
		for (ComponentTag ct : l) {
			set(ct);
		}
	}

	friend std::ostream& operator<<(std::ostream& out, const ComponentsSet& cs);

	template <typename T>
	void set_component() {
		TypeId ti = TypeInfo::from<T>();
		ComponentTag tag(ti);
		set(tag);
	}
};

std::ostream& operator<<(std::ostream& out, const ComponentsSet& cs);
}  // namespace ecs
}  // namespace mephisto

template <>
struct std::hash<mephisto::ecs::ComponentsSet> {
	std::size_t operator()(const mephisto::ecs::ComponentsSet& cset) const noexcept {
		return std::hash<std::bitset<mephisto::ecs::ComponentTag::max>>{}(cset);
	}
};

#endif
