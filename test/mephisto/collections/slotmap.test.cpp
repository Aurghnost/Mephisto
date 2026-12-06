#include "mephisto/tests/unittest.hpp"

#include <mephisto/collections/slotmap.hpp>

using namespace mephisto;

void basics(Unittest & unit) {
	SlotMap sm(1000000000);
	unit.assert_is_equal<size_t>(sm.size(), 0);

	SlotMap::Slot s1 = sm.add();
	unit.assert(sm.mem(s1));
	unit.assert_is_equal<size_t>(sm.size(), 1);

	sm.remove(s1);
	unit.assert_is_equal<size_t>(sm.size(), 0);

	SlotMap::Slot s2 = sm.add();
	unit.assert_is_equal<SlotMap::Slot::Index>(s1.indice,s2.indice);

	unit.assert_fail(sm.mem(s1));
	unit.assert(sm.mem(s2));
}

int main(int argc, char *argv[]) {
	Unittest unit;

	unit.add_test("Slotmap", basics);

	unit.run();
	return EXIT_SUCCESS;
}
