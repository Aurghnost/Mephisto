#include "mephisto/ecs/entitymanager.hpp"

using namespace mephisto;
using namespace ecs;

Entity EntityManager::add() {
	Entity::Id eid = _id_pool.add();
	Archetype* no_cmpnts_arch = archetypes.get(ComponentsSet{});	

	_entities.try_emplace(eid, Entity::Record{
		.arch = no_cmpnts_arch,
		.entry = no_cmpnts_arch->add_undefined(eid.indice)
	});
	return Entity(*this, eid);
}

Entity& Entity::add(ComponentTag::Value ctag) {
	Entity::Record& rec = _em.record(_id);
	
	ComponentsSet new_set = rec.arch->tagset;
	new_set.set(ctag);

	Archetype * to = _em.archetypes.add(new_set);	

	rec = Entity::Record{
		.arch = to,
		.entry = to->acquire_from(*rec.arch, _id.indice, ctag),
	};

	return *this;
}

Entity& Entity::remove(ComponentTag::Value ctag) {
	Entity::Record& rec = _em.record(_id);
		
	ComponentsSet new_set = rec.arch->tagset;
	new_set.set(ctag, false);

	Archetype * to = _em.archetypes.add(new_set);	

	rec = Entity::Record{
		.arch = to,
		.entry = to->acquire_from(*rec.arch, _id.indice, ctag),
	};
	return *this;
}

