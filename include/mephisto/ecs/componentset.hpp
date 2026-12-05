#ifndef _MEPHISTO_ECS_COMPONENTSET_H_INCLUDED
#define _MEPHISTO_ECS_COMPONENTSET_H_INCLUDED

#include "mephisto/ecs/types.hpp"
#include "mephisto/ecs/component.hpp"

namespace mephisto {
	class ComponentsSet : public std::bitset<ComponentTag::max> {
	public:
		template <typename... Args>
		ComponentsSet(std::type_identity<Args>...) {
			(add_component<Args>(), ...);
		}

		ComponentsSet(std::initializer_list<ComponentTag> l) 
			: std::bitset<ComponentTag::max>() 
		{
			for (ComponentTag ct : l) {
				set(ct);
			}
		}

		friend std::ostream & operator<<(std::ostream& out, const ComponentsSet& cs);
	private:
		template <typename T>
		void add_component() {
			TypeId ti = TypeInfo::from<T>();
			ComponentTag tag(ti);
			set(tag);
		}
	};

	std::ostream & operator<<(std::ostream& out, const ComponentsSet& cs);
}

template<>
struct std::hash<mephisto::ComponentsSet> {
	std::size_t operator()(const mephisto::ComponentsSet& cset) const noexcept {
		return std::hash<std::bitset<mephisto::ComponentTag::max>>{}(cset);
	}
};

#endif
