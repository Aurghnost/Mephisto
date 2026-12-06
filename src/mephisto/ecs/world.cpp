#include "mephisto/ecs/world.hpp"
#include "mephisto/ecs/entity.hpp"

using namespace mephisto;
using namespace ecs;

Entity World::add() {
	Entity::Id eid = _id_pool.add();
	Archetype* no_cmpnts_arch = archetypes.get(ComponentsSet{});	

	_entities.try_emplace(eid, Entity::Record{
		.arch = no_cmpnts_arch,
		.entry = no_cmpnts_arch->add_undefined(eid.indice)
	});
	return Entity(*this, eid);
}
