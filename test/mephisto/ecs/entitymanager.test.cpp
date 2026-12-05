#include "mephisto/tests/unittest.hpp"

#include "mephisto/collections/slotmap.hpp"
#include "mephisto/ecs/types.hpp"
#include "mephisto/ecs/component.hpp"
#include "mephisto/ecs/componentset.hpp"

#include "mephisto/ecs/entitymanager.hpp"

#include "../../test_types.hpp"

using namespace mephisto; 

void add_remove_components(Unittest& unit) {
	ComponentsSet tagset(
			std::type_identity<TestDS>{}, 
			std::type_identity<TestDS2>{}
	); 

	EntityManager em;
	Archetypes& archs = em.archetypes();
	Archetype * empty_cmpnt_arch = archs.get(ComponentsSet{});

	unit.assert(archs.size() == 1);
	unit.assert(em.size() == 0);

	Entity e = em.add_entity();
	unit.assert(em.size() == 1);
	unit.assert(em.mem(e));

	auto rec = em.record(e);	
	unit.assert(rec.arch == empty_cmpnt_arch);

	em.add_component_undefined<TestDS>(e);
	unit.assert(archs.size() == 2);

	rec = em.record(e);	

	auto arch = rec.arch;
	unit.assert(e.indice == rec.entry);
	unit.assert(rec.arch->size() == 1);
	unit.assert(rec.arch->col_count() == 1);

	em.add_component_undefined<TestDS2>(e);
	unit.assert(archs.size() == 3);

	rec = em.record(e);
	unit.assert(rec.arch != nullptr);
	unit.assert(rec.arch != arch);

	unit.assert(arch->size() == 0);
	unit.assert(arch->col_count() == 1);
	unit.assert(rec.arch->col_count() == 2);
	unit.assert(rec.arch->size() == 1);

	Entity e2 = em.add_entity();
	unit.assert(em.size() == 2);
	unit.assert(em.mem(e2));

	auto rec2 = em.record(e2);
	unit.assert(rec2.arch == empty_cmpnt_arch);

	em.add_component_undefined<TestDS>(e2);

	em.remove_component<TestDS2>(e);	

	rec2 = em.record(e2);
	rec = em.record(e);

	unit.assert(rec.arch == rec2.arch);
	unit.assert(rec2.arch == arch);
	unit.assert(rec.arch == arch);
	unit.assert(rec.arch->size() == 2);
}

struct IterType1{
	TestDS * t1;
};
struct IterType12{
	TestDS * t1;
	TestDS2 * t2;
};

void iteration_over_entities(Unittest& unit) {
	ComponentsSet tagset(
		std::type_identity<TestDS>{}, 
		std::type_identity<TestDS2>{}
	);

	EntityManager em;

	Entity e1 = em.add_entity();
	Entity e2 = em.add_entity();
	Entity e3 = em.add_entity();
	unit.assert(em.size() == 3);

	{
		auto it = em.begin<IterType12>(); 
		unit.assert(it == em.begin<IterType12>());
		unit.assert(it == em.end<IterType12>());
	}

	em.add_component_undefined<TestDS>(e1);
	em.add_component_undefined<TestDS2>(e1);
	em.add_component_undefined<TestDS>(e2);
	em.add_component_undefined<TestDS2>(e2);

	em.add_component_undefined<TestDS>(e3);

	{
		auto it = em.begin<IterType12>();
		unit.assert(it == em.begin<IterType12>());
		unit.assert(it != em.end<IterType12>());
		it++;
		it++;
		unit.assert(it == em.end<IterType12>());
	}

	{
		auto it = em.begin<IterType1>();
		it++;
		it++;
		it++;
		unit.assert(it == em.end<IterType1>());
	}
}

int main(int argc, char *argv[]) {
	Unittest unit;

	unit.add_test("EntityManager creation", add_remove_components);
	unit.add_test("EntityManager iteration", iteration_over_entities);

	unit.run();
	return EXIT_SUCCESS;
}
