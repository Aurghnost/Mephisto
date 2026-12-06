#ifndef _MEPHISTO_ECS_WORLD_H_INCLUDED
#define _MEPHISTO_ECS_WORLD_H_INCLUDED

#include "mephisto/collections/slotmap.hpp"

#include "mephisto/ecs/entity.hpp"
#include "mephisto/ecs/archetype.hpp"
#include "mephisto/ecs/query.hpp"

#include "mephisto/ecs/world.fwd.hpp"
#include "mephisto/ecs/entity.fwd.hpp"

namespace mephisto {
	namespace ecs {
		class World {
		public:
			World() :
				_id_pool(1000)
			{
			}
			~World() {}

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
		#include "mephisto/ecs/world.tpp"
	}
}
#endif
