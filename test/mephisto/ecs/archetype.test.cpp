#include "mephisto/tests/unittest.hpp"
#include "../../test_types.hpp"

#include "mephisto/ecs/archetype.hpp"

using namespace mephisto;

void construction(Unittest& unit) {
	TypeId ti = TypeInfo::from<TestDS>();
	ComponentTag tag(ti);

	ComponentsSet tagset(
			std::type_identity<TestDS>{}, 
			std::type_identity<TestDS2>{}
	);

	Archetypes archetypes;
	unit.assert(archetypes.size() == 1);
	Archetype * arch_empty = archetypes.get(ComponentsSet{});
	for (std::size_t ctag_i = 0; ctag_i < ComponentTag::max; ctag_i++) {
		ComponentTag::Value ctag = static_cast<ComponentTag::Value>(ctag_i);
		ArchetypeEdge edge = arch_empty->edge(ctag);
		unit.assert(!edge.in);
		unit.assert(edge.add == nullptr);
	}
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

void iteration_over_nodes(Unittest& unit) {
	ComponentsSet tagset(
			std::type_identity<TestDS>{}, 
			std::type_identity<TestDS2>{}
	);

	Archetypes archetypes;

	Archetype* arch = archetypes.add(tagset);

	{
		auto it = archetypes.begin(tagset);
		unit.assert(&(*it) == arch);
		it++; 
		unit.assert(&(*it) == nullptr);
		unit.assert(it == archetypes.end());
	}

	{
		auto it = archetypes.begin<IterType>();
		unit.assert(&(*it) == arch);
		it++; 
		unit.assert(&(*it) == nullptr);
		unit.assert(it == archetypes.end());
	}

	// ISSUE: 
	// arcs allow to jump one component by one component -> jump of 2 isn't found
	// -> idea to solve it : add an array in Archetypes giving for all components 
	// the archetypes including it. Then, when adding an archetype, one doesn't search 
	// for a one "ctag" component jump but for a bigger jump
	// TODO:
	// When considering archetypes with a component [t] to add:
	// we associate a set [S(t)] of all archetype [A] s.t. [t in A]
	// When creating archetype [A_n], for all [t] check the subset [S'] of [S(t)] which include [A_n components]
	// If [Card(S') == 0] -> nullptr
	// If [Card(S') == 1] -> point to this unique element -> NO (may have more) : exactly the archetype with [A_n] components + [t]
	// Else (Card(S') > 1)
	// 		Add a new empty archetype with components [A_n] components + [t] using the same process
	// 		point to this unique element
	// -> need to extract subset fast
	// When considering archetypes with a component [t] to substract:
	//
	{
		auto it = archetypes.begin(ComponentsSet{});
		it++;
		unit.assert(it == arch);
		it++;
		unit.assert(it == archetypes.end());
	}
}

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
	unit.add_test("Archetypes iteration", iteration_over_nodes);
	unit.add_test("Archetypes iteration over entities", iteration_over_entities);

	unit.run();

	return EXIT_SUCCESS;
}
