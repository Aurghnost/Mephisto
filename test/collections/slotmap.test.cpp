#include "unittest.hpp"

#include <mephisto/collections/slotmap.hpp>

using namespace mephisto;

unittest_init();

unittest(
	unittest_test("Slotmap", {
		SlotMap sm(2500000000);
		unittest_assert(sm.size() == 0, "");

		SlotMap::Slot s1 = sm.add();
		unittest_assert(sm.mem(s1), "");
		unittest_assert(sm.size() == 1, "");

		sm.remove(s1);
		unittest_assert(sm.size() == 0, "");

		SlotMap::Slot s2 = sm.add();
		unittest_assert(s1.indice == s2.indice, "");

		unittest_assert(!sm.mem(s1), "");
		unittest_assert(sm.mem(s2), "")
	}, UNITTEST_DONE);
)
