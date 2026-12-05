#include "mephisto/tests/unittest.hpp"

#include <mephisto/collections/sparseset.hpp>

#include "../../test_types.hpp"

using namespace mephisto;

void basics(Unittest & unit) {
	SparseSet<TestDS> ss(32, 32);
	unit.assert_is_equal<size_t>(ss.size(), 0);

	ss.add(1, TestDS(3, 4, 5));
	unit.assert(ss.mem(1));

	unit.assert_no_catch<std::out_of_range>([&]() {
			ss.find(1);
	});
	unit.assert_catch<std::out_of_range>([&](){
			ss.find(2);
	});
	
	unit.assert(ss.index(1) == 0);
	unit.assert(*ss.get(0) == TestDS(3, 4, 5));
}

void iteration(Unittest & unit) {
	SparseSet<TestDS> ss(32, 32);

	ss.add(3, TestDS(3, 4, 5));
	ss.add(1, TestDS(1, 2, 3));
	ss.add(4, TestDS(4, 2, 3));

	SparseSet<TestDS>::Iterator it = ss.begin();
	unit.assert_is_equal<TestDS>(*it++, TestDS(3, 4, 5));
	unit.assert_is_equal<TestDS>(*it++, TestDS(1, 2, 3));
	unit.assert_is_equal<TestDS>(*it++, TestDS(4, 2, 3));
	unit.assert_is_equal<SparseSet<TestDS>::Iterator>(it, ss.end());
}

int main(int argc, char *argv[]) {
	Unittest unit;
	unit.add_test("SparseSet basics", basics);
	unit.add_test("SparseSet iteration", iteration);

	unit.run();
	return EXIT_SUCCESS;
}
