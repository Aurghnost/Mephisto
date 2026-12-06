#include "mephisto/tests/unittest.hpp"

#include "mephisto/collections/slotmap.hpp"
#include "mephisto/ecs/types.hpp"
#include "mephisto/ecs/component.hpp"
#include "mephisto/ecs/componentset.hpp"

#include "mephisto/ecs/entitymanager.hpp"

#include "../../test_types.hpp"

using namespace mephisto; 
using namespace ecs;

struct IterType{
	TestDS * t1;
	TestDS2 * t2;
};
struct IterType1{
	TestDS * t1;
};

void test_query(Unittest& unit) {
	ComponentsSet tagset(
			std::type_identity<TestDS>{}, 
			std::type_identity<TestDS2>{}
	); 

	EntityManager em;

	Entity e1 = em.add()
		.add<TestDS>(TestDS(1, 2, 3));
	
	Entity e2 = em.add()
		.add<TestDS>(TestDS(3, 4, 5))
		.add<TestDS2>();

	{
		Query<IterType> q = em.query<IterType>();
		auto qit = q.begin();
		unit.assert(*(qit->t1) == TestDS(3, 4, 5));
		qit++;
		unit.assert(qit == q.end());
	}
	{
		Query<IterType1> q = em.query<IterType1>();
		auto qit = q.begin();
		unit.assert(*(qit->t1) == TestDS(1, 2, 3));
		qit++;
		unit.assert(*(qit->t1) == TestDS(3, 4, 5));
		qit++;
		unit.assert(qit == q.end());
	}
}

void test_add_remove_components(Unittest& unit) {
	ComponentsSet tagset(
			std::type_identity<TestDS>{}, 
			std::type_identity<TestDS2>{}
	); 

	EntityManager em;
	Archetype * empty_cmpnt_arch = em.archetypes.get(ComponentsSet{});

	unit.assert(em.archetypes.size() == 1);
	unit.assert(em.size() == 0);

	Entity e = em.add();
	unit.assert(em.size() == 1);
	unit.assert(em.mem(e));

	auto rec = em.record(e.id());	
	unit.assert(rec.arch == empty_cmpnt_arch);

	e.add<TestDS>();
	unit.assert(em.archetypes.size() == 2);

	rec = em.record(e.id());	

	auto arch = rec.arch;
	unit.assert(e.id().indice == rec.entry);
	unit.assert(rec.arch->size() == 1);
	unit.assert(rec.arch->col_count() == 1);

	e.add<TestDS2>();
	unit.assert(em.archetypes.size() == 3);

	rec = em.record(e.id());
	unit.assert(rec.arch != nullptr);
	unit.assert(rec.arch != arch);

	unit.assert(arch->size() == 0);
	unit.assert(arch->col_count() == 1);
	unit.assert(rec.arch->col_count() == 2);
	unit.assert(rec.arch->size() == 1);

	Entity e2 = em.add();
	unit.assert(em.size() == 2);
	unit.assert(em.mem(e2));

	auto rec2 = em.record(e2.id());
	unit.assert(rec2.arch == empty_cmpnt_arch);

	e2.add<TestDS>();

	e.remove<TestDS2>();	

	rec2 = em.record(e2.id());
	rec = em.record(e.id());

	unit.assert(rec.arch == rec2.arch);
	unit.assert(rec2.arch == arch);
	unit.assert(rec.arch == arch);
	unit.assert(rec.arch->size() == 2);
}

int main(int argc, char *argv[]) {
	Unittest unit;

	unit.add_test("EntityManager creation", test_add_remove_components);
	unit.add_test("EntityManager queries", test_query);

	unit.run();
	return EXIT_SUCCESS;
}
