#include <mephisto/core/collections/slotmap.hpp>

#include "mephisto/debug/unittest.hpp"

using namespace mephisto;

void basics(Unittest &unit) {
	SlotMap sm(1000000000);
	unit.assert_is_equal<size_t>(sm.size(), 0);

	SlotMap::Slot s1 = sm.add();
	unit.assert(sm.contains(s1));
	unit.assert_is_equal<size_t>(sm.size(), 1);

	sm.remove(s1);
	unit.assert_is_equal<size_t>(sm.size(), 0);

	SlotMap::Slot s2 = sm.add();
	unit.assert_is_equal<SlotMap::Slot::Index>(s1.indice, s2.indice);

	unit.assert_fail(sm.contains(s1));
	unit.assert(sm.contains(s2));
}

int main(int argc, char *argv[]) {
	Unittest unit;

	unit.add_test("Slotmap", basics);

	unit.run(std::cerr);
	return EXIT_SUCCESS;
}
