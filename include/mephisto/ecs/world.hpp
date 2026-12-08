#ifndef _MEPHISTO_ECS_WORLD_H_INCLUDED
#define _MEPHISTO_ECS_WORLD_H_INCLUDED

#include "mephisto/collections/slotmap.hpp"
#include "mephisto/ecs/archetype.hpp"
#include "mephisto/ecs/entity.fwd.hpp"
#include "mephisto/ecs/entity.hpp"
#include "mephisto/ecs/pipeline.hpp"
#include "mephisto/ecs/query.hpp"
#include "mephisto/ecs/system.hpp"
#include "mephisto/ecs/world.fwd.hpp"

namespace mephisto {
namespace ecs {
class World {
   public:
	World(std::size_t entity_capacity, std::size_t query_capacity)
		: _eid_pool(entity_capacity), _qid_pool(query_capacity) {}
	~World() = default;

	Entity entity();

	template <typename... Args>
	Query query();
	Query query(ComponentsSet tagset);

	Query::Cache& execute(Query query);

	bool contains(Entity e) const noexcept { return _eid_pool.contains(e.id()); }

	std::size_t size() const noexcept { return _eid_pool.size(); }

	Entity::Record& record(Entity::Id id) { return _entities[id]; }

	Entity get(Entity::Id);

	Archetypes archetypes;

   private:
	SlotMap _eid_pool;	//! Pool of Entity IDs
	SlotMap _qid_pool;	//! Pool of Query Ids
	std::unordered_map<Entity::Id, Entity::Record>
		_entities;	//! Associates to each entity it's data localization
	std::unordered_map<Query::Id, Query::Cache>
		_queries_cache;	 //! Associates to each query it's eventually cached result
	Pipeline _pl;
};
#include "mephisto/ecs/world.tpp"
}  // namespace ecs
}  // namespace mephisto
#endif
