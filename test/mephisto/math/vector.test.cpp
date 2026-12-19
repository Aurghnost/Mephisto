#include "mephisto/math/vector.hpp"
#include "mephisto/math/utils.hpp"

#include "mephisto/debug/unittest.hpp"

using mephisto::Unittest;
using mephisto::math::near;
using mephisto::math::Vector;

namespace {
void vector_hashing(Unittest& t) {
	std::hash<Vector<3>> hash_v3{};
	const Vector<3> v1{1.0f, 2.0f, 3.0f};
	const Vector<3> v2{1.0f, 2.0f, 3.0f};

	t.assert(hash_v3(v1) == hash_v3(v2));
}

void vector_construction_and_access(Unittest& t) {
	const Vector<3> v{1.0f, 2.0f, 3.0f};
	t.assert(near(v.get(0), 1.0f));
	t.assert(near(v.get(1), 2.0f));
	t.assert(near(v.get(2), 3.0f));
	t.assert(near(v.get(1), 2.0f));
}

void vector_addition_subtraction_and_negation(Unittest& t) {
	const Vector<3> a{1.0f, 2.0f, 3.0f};
	const Vector<3> b{4.0f, 5.0f, 6.0f};
	const auto sum = a + b;
	const auto difference = b - a;
	const auto negative = -a;

	t.assert(near(sum.get(0), 5.0f) && near(sum.get(1), 7.0f) && near(sum.get(2), 9.0f));
	t.assert(near(difference.get(0), 3.0f) && near(difference.get(1), 3.0f) &&
			 near(difference.get(2), 3.0f));
	t.assert(near(negative.get(0), -1.0f) && near(negative.get(1), -2.0f) &&
			 near(negative.get(2), -3.0f));
}

void vector_compound_addition_and_scalar_multiplication(Unittest& t) {
	Vector<3> v{1.0f, 2.0f, 3.0f};
	v += Vector<3>{2.0f, 3.0f, 4.0f};
	const auto right = v * 2.0f;
	const auto left = 2.0f * v;

	t.assert(near(v.get(0), 3.0f) && near(v.get(1), 5.0f) && near(v.get(2), 7.0f));
	for (unsigned i = 0; i < 3; ++i) {
		t.assert(near(right.get(i), left.get(i)));
		t.assert(near(right.get(i), v.get(i) * 2.0f));
	}
}

void vector_dot_cross_and_norm(Unittest& t) {
	const Vector<3> x{1.0f, 0.0f, 0.0f};
	const Vector<3> y{0.0f, 1.0f, 0.0f};
	const auto z = x.cross(y);

	t.assert(near(x.dot(y), 0.0f));
	t.assert(near(x.dot(x), 1.0f));
	t.assert(near(z.get(0), 0.0f) && near(z.get(1), 0.0f) && near(z.get(2), 1.0f));
	t.assert(near(Vector<3>{3.0f, 4.0f, 0.0f}.distance_norm2(), 5.0f));
}

void vector_normalization(Unittest& t) {
	const Vector<2> source{3.0f, 4.0f};
	const auto normalized = source.normalized();
	Vector<2> in_place{3.0f, 4.0f};
	in_place.normalize();

	t.assert(near(normalized.get(0), 0.6f) && near(normalized.get(1), 0.8f));
	t.assert(near(in_place.get(0), 0.6f) && near(in_place.get(1), 0.8f));
	t.assert(near(normalized.distance_norm2(), 1.0f));
}
}  // namespace

int main(int argc, char* argv[]) {
	Unittest unit;
	unit.add_test("vector hashing", vector_hashing);
	unit.add_test("vector construction and access", vector_construction_and_access);
	unit.add_test("vector arithmetic", vector_addition_subtraction_and_negation);
	unit.add_test("vector compound and scalar multiplication",
				  vector_compound_addition_and_scalar_multiplication);
	unit.add_test("vector dot, cross and norm", vector_dot_cross_and_norm);
	unit.add_test("vector normalization", vector_normalization);
	unit.run();
	return 0;
}
