#include "mephisto/ecs/entitymanager.hpp"

using namespace mephisto;

Entity EntityManager::add_entity() {
	Entity e = _id_pool.add();
	Archetype* no_cmpnts_arch = _archetypes.get(ComponentsSet{});	

	_entities.try_emplace(e, EntityRecord{
		.arch = no_cmpnts_arch,
		.entry = no_cmpnts_arch->add_undefined(e.indice)
	});
	return e;
}

Archetype * EntityManager::add_component_undefined(Entity id, ComponentTag::Value ctag) {
	EntityRecord& rec = record(id);

	ArchetypeEdge e = rec.arch->edge(ctag);

	if (e.in) {
		throw std::runtime_error("Trying to add a component to an entity already having it");
	}

	Archetype * to = e.add;
	if (to == nullptr) { // node has to be added to the graph
		ComponentsSet new_set = rec.arch->tagset;
		new_set.set(ctag);
	
		// if the graph is well constructed, arch should be a new node there, 
		// otherwise edge should have point to it
		Archetype* arch = _archetypes.add(new_set);
		to = arch;
	}
	rec = EntityRecord{
		.arch = to,
		.entry = to->acquire_from(*rec.arch, id.indice, ctag),
	};

	return rec.arch;
}

void EntityManager::remove_component(Entity id, ComponentTag::Value ctag) {
	EntityRecord& rec = record(id);
	
	ArchetypeEdge e = rec.arch->edge(ctag);

	if (!e.in) {
		throw std::runtime_error("Trying to remove a component to an entity which doesn't have it");
	}

	Archetype * to = e.remove;
	if (to == nullptr) {
		ComponentsSet new_set = rec.arch->tagset;
		new_set.set(ctag, false);
		if (!new_set.none()) {
			Archetype* arch = _archetypes.add(new_set);
			to = arch;
		}
	}
	if (to == nullptr) {
		rec.arch = to;
		return;
	}
	rec = EntityRecord{
		.arch = to,
		.entry = to->acquire_from(*rec.arch, id.indice, ctag),
	};
}

