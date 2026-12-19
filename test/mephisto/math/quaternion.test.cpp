#include "mephisto/math/quaternion.hpp"

#include <cmath>

#include "mephisto/debug/unittest.hpp"

using mephisto::Unittest;
using mephisto::math::Quaternion;
using mephisto::math::Vector;

namespace {
bool near(float a, float b, float eps = 1e-5f) { return std::fabs(a - b) <= eps; }

void quaternion_identity_and_components(Unittest& t) {
	const Quaternion q;
	t.assert(near(q.scalar(), 1.0f));
	const auto v = q.vector();
	t.assert(near(v.get(0), 0.0f) && near(v.get(1), 0.0f) && near(v.get(2), 0.0f));
}

void quaternion_axis_angle_constructor(Unittest& t) {
	const Quaternion q(mephisto::math::rad(90.0f), Vector<3>{0.0f, 0.0f, 1.0f});
	t.assert(near(q.scalar(), std::sqrt(0.5f)));
	const auto v = q.vector();
	t.assert(near(v.get(0), 0.0f));
	t.assert(near(v.get(1), 0.0f));
	t.assert(near(v.get(2), std::sqrt(0.5f)));
}

void quaternion_conjugate(Unittest& t) {
	const Quaternion q(mephisto::math::rad(60.0f), Vector<3>{1.0f, 0.0f, 0.0f});
	const auto conjugate = q.conjugate();
	t.assert(near(conjugate.scalar(), q.scalar()));
	const auto original_vector = q.vector();
	const auto conjugate_vector = conjugate.vector();
	for (unsigned i = 0; i < 3; ++i)
		t.assert(near(conjugate_vector.get(i), -original_vector.get(i)));
}

void quaternion_axis_rotations(Unittest& t) {
	const auto x = Quaternion::rotation_x(mephisto::math::rad(90.0f));
	const auto y = Quaternion::rotation_y(mephisto::math::rad(90.0f));
	const auto z = Quaternion::rotation_z(mephisto::math::rad(90.0f));
	const float half = std::sqrt(0.5f);

	t.assert(near(x.scalar(), half) && near(x.vector().get(0), half));
	t.assert(near(y.scalar(), half) && near(y.vector().get(1), half));
	t.assert(near(z.scalar(), half) && near(z.vector().get(2), half));
}

void quaternion_multiplication_identity(Unittest& t) {
	const Quaternion identity;
	const Quaternion q(mephisto::math::rad(45.0f), Vector<3>{0.0f, 1.0f, 0.0f});
	const auto product = q * identity;
	for (unsigned i = 0; i < 4; ++i) t.assert(near(product.get(i), q.get(i)));
}
}  // namespace

int main(int argc, char* argv[]) {
	Unittest unit;
	unit.add_test("quaternion identity and components", quaternion_identity_and_components);
	unit.add_test("quaternion axis-angle constructor", quaternion_axis_angle_constructor);
	unit.add_test("quaternion conjugate", quaternion_conjugate);
	unit.add_test("quaternion axis rotations", quaternion_axis_rotations);
	unit.add_test("quaternion multiplication identity", quaternion_multiplication_identity);
	unit.run(std::cerr);
	return 0;
}
