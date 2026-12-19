#include "mephisto/core/ecs/archetype.hpp"

#include "../../test_types.hpp"
#include "mephisto/debug/unittest.hpp"

using namespace mephisto;
using namespace ecs;

void construction(Unittest& unit) {
	TypeId ti = TypeInfo::from<Transform>();
	ComponentTag tag(ti);

	ComponentsSet tagset(std::type_identity<Transform>{}, std::type_identity<Transform2>{});

	Archetypes archetypes;
	unit.assert(archetypes.size() == 1);

	Archetype& arch = archetypes.add(tagset);

	unit.assert(archetypes.size() == 2);
	unit.assert(arch.size() == 0);
	unit.assert(arch.col_count() == 2);

	arch.add_undefined(0);

	unit.assert(arch.size() == 1);
	arch.set<Transform>(0, Transform(3, 4, 5));

	Transform& t = arch.get<Transform>(0);
	unit.assert(t == Transform(3, 4, 5));
}

void deletion(Unittest& unit) {
	TypeId ti = TypeInfo::from<Transform>();
	ComponentTag tag(ti);

	ComponentsSet tagset(std::type_identity<Transform>{}, std::type_identity<Transform2>{});

	Archetypes archetypes;

	Archetype& arch = archetypes.add(tagset);

	unit.assert(arch.size() == 0);

	arch.add_undefined(0);
	unit.assert(arch.size() == 1);
	arch.kill(0);
	unit.assert(arch.size() == 0);
}

void iteration_over_entities(Unittest& unit) {
	ComponentsSet tagset(std::type_identity<Transform>{}, std::type_identity<Transform2>{});
	Archetypes archetypes;
	Archetype& arch = archetypes.add(tagset);

	arch.add_undefined(0);
	Transform& t0 = arch.set<Transform>(0, Transform(3, 4, 5));
	Transform& t0_c = arch.get<Transform>(0);
	unit.assert(&t0 == &t0_c);

	arch.add_undefined(1);
	Transform& t1 = arch.set<Transform>(1, Transform(7, 8, 9));
	Transform& t1_c = arch.get<Transform>(1);
	unit.assert(&t1 == &t1_c);

	arch.add_undefined(2);
	Transform& t2 = arch.set<Transform>(2, Transform(-1, -2, -3));
	Transform& t2_c = arch.get<Transform>(2);
	unit.assert(&t2 == &t2_c);

	unit.assert(arch.size() == 3);

	{  // Iterating on 2 components
		auto it = arch.begin<Transform, Transform2>();
		unit.assert(std::get<Transform*>(*it) == &t0);
		unit.assert(*std::get<Transform*>(*it) == t0);
		it++;
		unit.assert(std::get<Transform*>(*it) == &t1);
		unit.assert(*std::get<Transform*>(*it) == t1);
		it++;
		unit.assert(std::get<Transform*>(*it) == &t2);
		unit.assert(*std::get<Transform*>(*it) == t2);
		it++;
		unit.assert(it == arch.end<Transform, Transform2>());
	}
}

int main(int argc, char* argv[]) {
	Unittest unit;

	unit.add_test("Archetypes creation", construction);
	unit.add_test("Archetype deletion", construction);
	unit.add_test("Archetype iteration over entities", iteration_over_entities);

	unit.run(std::cerr);

	return EXIT_SUCCESS;
}
