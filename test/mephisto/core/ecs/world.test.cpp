#include "mephisto/core/ecs/world.hpp"

#include "../../test_types.hpp"
#include "mephisto/core/collections/slotmap.hpp"
#include "mephisto/core/ecs/component.hpp"
#include "mephisto/core/ecs/componentset.hpp"
#include "mephisto/core/ecs/types.hpp"
#include "mephisto/debug/unittest.hpp"

using namespace mephisto;
using namespace ecs;

void test_query(Unittest& unit) {
	ComponentsSet tagset12(std::type_identity<Transform>{}, std::type_identity<Transform2>{});
	ComponentsSet tagset1(std::type_identity<Transform>{});

	World world(1000, 5);

	Entity e1 = world.entity().add<Transform>(Transform(1, 2, 3));
	Entity e2 = world.entity().add<Transform>(Transform(3, 4, 5)).add<Transform2>();

	Transform& t1 = e1.get<Transform>();
	Transform& t2 = e2.get<Transform>();

	{
		Query q = world.query<Transform, Transform2>();
		Query::Cache& qc = world.execute(q);

		unit.assert(qc.size() == 1);

		Archetype* arch = qc.archetype(0);
		unit.assert(arch->size() == 1);
		unit.assert(arch->col_count() == 2);

		auto qit = qc.begin<Transform, Transform2>();
		unit.assert(std::get<Transform*>(*qit) == &t2);
		qit++;
		unit.assert(qit == qc.end<Transform, Transform2>());
	}

	{
		Query q = world.query(tagset1);
		Query::Cache& qc = world.execute(q);

		unit.assert(qc.size() == 2);

		auto qit = qc.begin<Transform>();
		unit.assert(std::get<Transform*>(*qit) == &t1);
		qit++;
		unit.assert(std::get<Transform*>(*qit) == &t2);
		qit++;
		unit.assert(qit == qc.end<Transform>());
	}

	{
		Query q = world.query(tagset1);

		q.foreach<Transform>(world, [](Transform* t) {
			t->x += 1;
			t->y += 1;
			t->z += 1;
		});

		unit.assert(t1 == Transform(2, 3, 4));
		unit.assert(t2 == Transform(4, 5, 6));
	}
}

void test_add_remove_components(Unittest& unit) {
	ComponentsSet tagset(std::type_identity<Transform>{}, std::type_identity<Transform2>{});

	World world(1000, 5);
	Archetype& empty_cmpnt_arch = world.archetypes.get(ComponentsSet{});

	unit.assert(world.archetypes.size() == 1);
	unit.assert(world.size() == 0);

	Entity e = world.entity();
	unit.assert(world.size() == 1);
	unit.assert(world.contains(e));

	auto rec = world.record(e.id());
	unit.assert(rec.arch == &empty_cmpnt_arch);
	e.add<Transform>(1, 2, 3);
	unit.assert(world.archetypes.size() == 2);

	rec = world.record(e.id());

	auto arch = rec.arch;
	unit.assert(e.id().indice == rec.entry);
	unit.assert(rec.arch->size() == 1);
	unit.assert(rec.arch->col_count() == 1);

	e.add<Transform2>();
	unit.assert(world.archetypes.size() == 3);

	rec = world.record(e.id());
	unit.assert(rec.arch != nullptr);
	unit.assert(rec.arch != arch);

	unit.assert(arch->size() == 0);
	unit.assert(arch->col_count() == 1);
	unit.assert(rec.arch->col_count() == 2);
	unit.assert(rec.arch->size() == 1);

	Entity e2 = world.entity();
	unit.assert(world.size() == 2);
	unit.assert(world.contains(e2));

	auto rec2 = world.record(e2.id());
	unit.assert(rec2.arch == &empty_cmpnt_arch);

	e2.add<Transform>();

	e.remove<Transform2>();

	rec2 = world.record(e2.id());
	rec = world.record(e.id());

	unit.assert(rec.arch == rec2.arch);
	unit.assert(rec2.arch == arch);
	unit.assert(rec.arch == arch);
	unit.assert(rec.arch->size() == 2);
}

int main(int argc, char* argv[]) {
	Unittest unit;

	unit.add_test("World creation", test_add_remove_components);
	unit.add_test("World queries", test_query);

	unit.run(std::cerr);
	return EXIT_SUCCESS;
}
