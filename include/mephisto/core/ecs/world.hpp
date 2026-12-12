#ifndef _MEPHISTO_ECS_WORLD_H_INCLUDED
#define _MEPHISTO_ECS_WORLD_H_INCLUDED

#include "mephisto/core/collections/slotmap.hpp"
#include "mephisto/core/ecs/archetype.hpp"
#include "mephisto/core/ecs/entity.fwd.hpp"
#include "mephisto/core/ecs/entity.hpp"
#include "mephisto/core/ecs/query.hpp"
#include "mephisto/core/ecs/world.fwd.hpp"

namespace mephisto {
namespace ecs {
/**
 */
class World {
   public:
	World(std::size_t entity_capacity, std::size_t query_capacity)
		: _eid_pool(entity_capacity), _qid_pool(query_capacity) {}
	~World() = default;

	//! Add a new empty (no components) entity to the world
	Entity entity();

	//! Kill an entity
	void kill(Entity e);
	void kill(Entity::Id eid);

	//! Construct a query on the world entities
	template <typename... Args>
	Query query();
	Query query(ComponentsSet tagset);

	//! Actually compute a query in the world
	Query::Cache& execute(Query query);

	//! Is true iff the entity is alive in the world
	bool contains(Entity e) const noexcept { return _eid_pool.contains(e.id()); }

	//! Number of entities in the world
	std::size_t size() const noexcept { return _eid_pool.size(); }

	/**
	 * Fetch an entity storage position.
	 * Position is given by an archetype pointer and a row index
	 */
	Entity::Record& record(Entity::Id id) { return _entities[id]; }

	//! Fetch an entity given it's ID
	Entity get(Entity::Id);

	Archetypes archetypes;	//! Storage of all entities components data

   private:
	SlotMap _eid_pool;	//! Pool of Entity IDs
	SlotMap _qid_pool;	//! Pool of Query Ids
	std::unordered_map<Entity::Id, Entity::Record>
		_entities;	//! Associates to each entity it's data localization
	std::unordered_map<Query::Id, Query::Cache>
		_queries_cache;	 //! Associates to each query it's eventually cached result
};
#include "mephisto/core/ecs/world.tpp"
}  // namespace ecs
}  // namespace mephisto
#endif
