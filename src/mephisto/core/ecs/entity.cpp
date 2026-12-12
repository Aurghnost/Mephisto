#include "mephisto/core/ecs/entity.hpp"

#include "mephisto/core/ecs/world.hpp"

using namespace mephisto;
using namespace ecs;

Entity::Entity(World &em, Id id) : _arch(em.record(_id).arch), _em(em), _id(id) {}

Entity &Entity::add_undefined(ComponentTag::Value ctag) {
	Entity::Record &rec = _em.record(_id);
	ComponentsSet new_set = rec.arch->tagset;
	new_set.set(ctag);

	Archetype &to = _em.archetypes.add(new_set);

	rec = Entity::Record{
		.arch = &to,
		.entry = to.acquire_from(*rec.arch, _id.indice, ctag),
	};
	_arch = &to;
	return *this;
}

Entity &Entity::remove(ComponentTag::Value ctag) {
	Entity::Record &rec = _em.record(_id);
	ComponentsSet new_set = rec.arch->tagset;
	new_set.set(ctag, false);

	Archetype &to = _em.archetypes.add(new_set);

	rec = Entity::Record{
		.arch = &to,
		.entry = to.acquire_from(*rec.arch, _id.indice, ctag),
	};
	_arch = &to;
	return *this;
}
