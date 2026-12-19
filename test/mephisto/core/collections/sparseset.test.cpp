#include <mephisto/core/collections/sparseset.hpp>

#include "../../test_types.hpp"
#include "mephisto/debug/unittest.hpp"

using namespace mephisto;

void basics(Unittest &unit) {
	SparseSet<Transform> ss(32, 32);
	unit.assert_is_equal<size_t>(ss.size(), 0);

	ss.add(1, Transform(3, 4, 5));
	unit.assert(ss.mem(1));

	unit.assert_no_catch<std::out_of_range>([&]() { ss.find(1); });
	unit.assert_catch<std::out_of_range>([&]() { ss.find(2); });

	unit.assert(ss.index(1) == 0);
	unit.assert(*ss.get(0) == Transform(3, 4, 5));
	unit.assert(*ss.find(1) == Transform(3, 4, 5));

	ss.add(2, Transform(4, 5, 6));
	unit.assert(ss.mem(2));
	ss.remove(1);

	unit.assert(!ss.mem(1));
	unit.assert(*ss.find(2) == Transform(4, 5, 6));
}

void iteration(Unittest &unit) {
	SparseSet<Transform> ss(32, 32);

	ss.add(3, Transform(3, 4, 5));
	ss.add(1, Transform(1, 2, 3));
	ss.add(4, Transform(4, 2, 3));

	SparseSet<Transform>::Iterator it = ss.begin();
	unit.assert_is_equal<Transform>(*it++, Transform(3, 4, 5));
	unit.assert_is_equal<Transform>(*it++, Transform(1, 2, 3));
	unit.assert_is_equal<Transform>(*it++, Transform(4, 2, 3));
	unit.assert_is_equal<SparseSet<Transform>::Iterator>(it, ss.end());
}

int main(int argc, char *argv[]) {
	Unittest unit;
	unit.add_test("SparseSet basics", basics);
	unit.add_test("SparseSet iteration", iteration);

	unit.run(std::cerr);
	return EXIT_SUCCESS;
}
