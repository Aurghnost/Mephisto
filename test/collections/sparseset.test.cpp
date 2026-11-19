
#include "unittest.hpp"

#include <mephisto/collections/sparseset.hpp>

using namespace mephisto;

struct TestDS {
	TestDS() : x(0), y(0), z(0) {}
	TestDS(int x, int y, int z) : x(x), y(y), z(z) {}
	int x;
	int y;
	int z;
};

unittest_init();

unittest(
	unittest_test("Sparseset", {
		SparseSet<TestDS> ss(32, 32);
		unittest_assert(ss.size() == 0, "");

	}, UNITTEST_DONE);

	unittest_test("SparseSet iteration", {

	}, UNITTEST_DONE);
)
