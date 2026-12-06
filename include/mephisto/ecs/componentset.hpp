#ifndef _MEPHISTO_ECS_COMPONENTSET_H_INCLUDED
#define _MEPHISTO_ECS_COMPONENTSET_H_INCLUDED

#include "mephisto/ecs/types.hpp"
#include "mephisto/ecs/component.hpp"

namespace mephisto {
	namespace ecs {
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
}

template<>
struct std::hash<mephisto::ecs::ComponentsSet> {
	std::size_t operator()(const mephisto::ecs::ComponentsSet& cset) const noexcept {
		return std::hash<std::bitset<mephisto::ecs::ComponentTag::max>>{}(cset);
	}
};

#endif
