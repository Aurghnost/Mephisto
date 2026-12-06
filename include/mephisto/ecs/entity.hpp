#ifndef _MEPHISTO_ECS_ENTITYMANAGER_H_INCLUDED
#define _MEPHISTO_ECS_ENTITYMANAGER_H_INCLUDED

#include <cstdint>
#include <functional>

#include "mephisto/ecs/archetype.hpp"

#include "mephisto/ecs/entity.fwd.hpp"
#include "mephisto/ecs/world.fwd.hpp"

namespace mephisto {
	namespace ecs {
		class Entity {
		public:
			using Id = SlotMap::Slot;
			using Record = struct {
				Archetype * arch; //! Archetype which contains the entity's data
				Archetype::Table::Id entry; //! Index of the entity's data in the archetype tables
			};
			Entity(World& em, Id id);
			~Entity() = default;

			template <typename C>
			Entity& add(C component);

			template <typename C>
			Entity& add();

			Entity& add(ComponentTag::Value ctag);
			
			template <typename C>
			Entity& remove();

			Entity& remove(ComponentTag::Value ctag);
		
			Id id() const noexcept {
				return _id;
			}
		private:
			Archetype * _arch;
			World& _em;
			Id _id;
		};

		#include "mephisto/ecs/entity.tpp"

	}
}
template <>
struct std::hash<mephisto::ecs::Entity::Record> {
	std::size_t operator()(const mephisto::ecs::Entity::Record& rec) const noexcept {
		return std::hash<mephisto::ecs::Archetype*>{}(rec.arch) ^ std::hash<mephisto::ecs::Archetype::Table::Id>{}(rec.entry);
	}
};


#endif
