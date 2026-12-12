#include "mephisto/core/ecs/world.hpp"

#include "mephisto/core/ecs/entity.hpp"

using namespace mephisto;
using namespace ecs;

Entity World::entity() {
	Entity::Id eid = _eid_pool.add();
	Archetype& no_cmpnts_arch = archetypes.get(ComponentsSet{});

	_entities.try_emplace(eid, Entity::Record{.arch = &no_cmpnts_arch,
											  .entry = no_cmpnts_arch.add_undefined(eid.indice)});
	return Entity(*this, eid);
}

void World::kill(Entity e) { kill(e.id()); }

void World::kill(Entity::Id eid) {
	Entity::Record& rec = _entities.at(eid);
	rec.arch->kill(eid.indice);
	_eid_pool.remove(eid);
	_entities.erase(eid);
}

Query World::query(ComponentsSet tagset) {
	Query::Id qid = _qid_pool.add();

	return Query(tagset, qid);
}

Entity World::get(Entity::Id eid) { return Entity(*this, eid); }

Query::Cache& World::execute(Query query) {
	if (!_queries_cache.contains(query.id())) {
		std::bitset<Archetypes::max> archs;
		archs.set();

		for (std::size_t ctag_i = 0; ctag_i < ComponentTag::max; ctag_i++) {
			ComponentTag::Value ctag = static_cast<ComponentTag::Value>(ctag_i);

			if (query.tagset.test(ctag)) {
				archs &= archetypes.components_map[ctag];
			}
		}

		_queries_cache.try_emplace(query.id(), archetypes.get(archs));
	}

	return _queries_cache.at(query.id());
}
