#include "mephisto/tests/unittest.hpp"
#include "../../test_types.hpp"

#include "mephisto/ecs/archetype.hpp"

using namespace mephisto;
using namespace ecs;

void construction(Unittest& unit) {
	TypeId ti = TypeInfo::from<TestDS>();
	ComponentTag tag(ti);

	ComponentsSet tagset(
			std::type_identity<TestDS>{}, 
			std::type_identity<TestDS2>{}
	);

	Archetypes archetypes;
	unit.assert(archetypes.size() == 1);

	Archetype* arch = archetypes.add(tagset);
	
	unit.assert(archetypes.size() == 2);
	unit.assert(arch->size() == 0);
	unit.assert(arch->col_count() == 2);

	arch->add_undefined(0);

	unit.assert(arch->size() == 1); 
	arch->set<TestDS>(0, TestDS(3, 4, 5)); 
}

struct IterType{
	TestDS * t1;
	TestDS2 * t2;
};

void iteration_over_entities(Unittest& unit) {
	ComponentsSet tagset(
			std::type_identity<TestDS>{}, 
			std::type_identity<TestDS2>{}
	);
	Archetypes archetypes;
	Archetype* arch = archetypes.add(tagset);

	arch->add_undefined(0);
	arch->set<TestDS>(0, TestDS(3, 4, 5));
	arch->add_undefined(1);
	arch->set<TestDS>(1, TestDS(7, 8, 9));
	arch->add_undefined(2);
	arch->set<TestDS>(2, TestDS(-1, -2, -3));

	auto it = arch->begin<IterType>();
	unit.assert(*(*it).t1 == TestDS(3, 4, 5));
	it++;
	unit.assert(*(*it).t1 == TestDS(7, 8, 9));
	it++;
	unit.assert(*(*it).t1 == TestDS(-1, -2, -3));
	it++;
	unit.assert(it == arch->end<IterType>());
}

int main(int argc, char *argv[]) { 
	Unittest unit;

	unit.add_test("Archetypes creation", construction);
	unit.add_test("Archetype iteration over entities", iteration_over_entities);

	unit.run();

	return EXIT_SUCCESS;
}
