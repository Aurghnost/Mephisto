#ifndef _MEPHISTO_ECS_ENTITYMANAGER_H_INCLUDED
#define _MEPHISTO_ECS_ENTITYMANAGER_H_INCLUDED

#include <cstdint>
#include <functional>

#include "mephisto/collections/slotmap.hpp"
#include "mephisto/ecs/archetype.hpp"
#include "mephisto/ecs/query.hpp"

namespace mephisto {
	namespace ecs {
		class Entity {
		public:
			using Id = SlotMap::Slot;
			using Record = struct {
				Archetype * arch; //! Archetype which contains the entity's data
				Archetype::Table::Id entry; //! Index of the entity's data in the archetype tables
			};
			Entity(EntityManager& em, Id id) :
				_em(em),
				_id(id)
			{}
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
			EntityManager& _em;
			Id _id;
		};


		class EntityManager {
		public:
			EntityManager() :
				_id_pool(1000)
			{
			}
			~EntityManager() {}

			Entity add_entity(ComponentsSet cset);

			Entity add();

			template <typename T>
			Query<T> query();

			bool mem(Entity e) const noexcept {
				return _id_pool.mem(e.id());
			}

			std::size_t size() const noexcept {
				return _id_pool.size();
			}

			Entity::Record& record(Entity::Id id) {
				return _entities[id];
			}

			std::unordered_map<Entity::Id, Entity::Record>& entities() {
				return _entities;
			}

			Archetypes archetypes;
		private:
			SlotMap _id_pool;
			std::unordered_map<Entity::Id, Entity::Record> _entities;
		};
	}
}
template <>
struct std::hash<mephisto::ecs::Entity::Record> {
	std::size_t operator()(const mephisto::ecs::Entity::Record& rec) const noexcept {
		return std::hash<mephisto::ecs::Archetype*>{}(rec.arch) ^ std::hash<mephisto::ecs::Archetype::Table::Id>{}(rec.entry);
	}
};

#include "mephisto/ecs/entitymanager.tpp"

#endif
