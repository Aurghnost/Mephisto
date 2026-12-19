#include "mephisto/math/matrix.hpp"

#include <cmath>

#include "mephisto/debug/unittest.hpp"

using mephisto::Unittest;
using mephisto::math::Matrix;
using mephisto::math::Vector;
using mephisto::math::Quaternion;

namespace {
bool near(float a, float b, float eps = 1e-5f) { return std::fabs(a - b) <= eps; }

void matrix_identity(Unittest& t) {
	const auto identity = Matrix<3>::identity();
	for (unsigned i = 0; i < 3; ++i) {
		for (unsigned j = 0; j < 3; ++j) {
			t.assert(near(identity.get(i, j), i == j ? 1.0f : 0.0f));
		}
	}
}

void matrix_element_access(Unittest& t) {
	Matrix<2> m;
	m(0, 0) = 1.0f;
	m(0, 1) = 2.0f;
	m(1, 0) = 3.0f;
	m(1, 1) = 4.0f;
	t.assert(near(m.get(0, 0), 1.0f));
	t.assert(near(m.get(0, 1), 2.0f));
	t.assert(near(m.get(1, 0), 3.0f));
	t.assert(near(m.get(1, 1), 4.0f));
}

void matrix_multiplication(Unittest& t) {
	Matrix<2> a;
	a(0, 0) = 1.0f;
	a(0, 1) = 2.0f;
	a(1, 0) = 3.0f;
	a(1, 1) = 4.0f;

	Matrix<2> b;
	b(0, 0) = 5.0f;
	b(0, 1) = 6.0f;
	b(1, 0) = 7.0f;
	b(1, 1) = 8.0f;

	const auto product = a * b;
	t.assert(near(product.get(0, 0), 19.0f));
	t.assert(near(product.get(0, 1), 22.0f));
	t.assert(near(product.get(1, 0), 43.0f));
	t.assert(near(product.get(1, 1), 50.0f));

	const auto unchanged = a * Matrix<2>::identity();
	for (unsigned i = 0; i < 2; ++i)
		for (unsigned j = 0; j < 2; ++j) t.assert(near(unchanged.get(i, j), a.get(i, j)));
}

void matrix_transpose(Unittest& t) {
	Matrix<3> m;
	float value = 1.0f;
	for (unsigned i = 0; i < 3; ++i)
		for (unsigned j = 0; j < 3; ++j) m(i, j) = value++;

	const auto transposed = m.transposed();
	t.assert(near(transposed.get(0, 1), m.get(1, 0)));
	t.assert(near(transposed.get(2, 0), m.get(0, 2)));

	m.transpose();
	for (unsigned i = 0; i < 3; ++i)
		for (unsigned j = 0; j < 3; ++j) t.assert(near(m.get(i, j), transposed.get(i, j)));

	m.transpose();
	for (unsigned i = 0; i < 3; ++i)
		for (unsigned j = 0; j < 3; ++j)
			t.assert(near(m.get(i, j), value - 9.0f + (float)i * 3.f + (float)j));
}

void matrix_rotation_identity(Unittest& t) {
	const Quaternion q;
	Matrix<4> m = mephisto::math::rotation(q);

	t.assert(m == Matrix<4>::identity());
}

void matrix_90_rotation(Unittest& t) {
	{
	const Quaternion q = Quaternion::rotation_x(mephisto::math::rad(90.f));

	Matrix<4> m = mephisto::math::rotation(q);
	t.assert(near(m(0, 0), 1.f));
	t.assert(near(m(1, 2), -1.f));
	t.assert(near(m(2, 1), 1.f));
	}

	{
	const Quaternion q = Quaternion::rotation_z(mephisto::math::rad(90.f));

	Matrix<4> m = mephisto::math::rotation(q);
	t.assert(near(m(2, 2), 1.f));
	t.assert(near(m(0, 1), -1.f));
	t.assert(near(m(1, 0), 1.f));
	}

}

void matrix_any_rotation(Unittest& t) {

	{
	Quaternion q(
		mephisto::math::rad(60.f),
		mephisto::math::Vector<3>{1.f, 2.f, 3.f}
	);
	Matrix<4> m = mephisto::math::rotation(q);

	t.assert(m * m.transposed() <=> Matrix<4>::identity());
	}
}
}  // namespace

int main(int argc, char* argv[]) {
	Unittest unit;
	unit.add_test("matrix identity", matrix_identity);
	unit.add_test("matrix element access", matrix_element_access);
	unit.add_test("matrix multiplication", matrix_multiplication);
	unit.add_test("matrix transpose", matrix_transpose);
	unit.add_test("matrix rotation identity", matrix_rotation_identity);
	unit.add_test("matrix rotation 90°", matrix_90_rotation);
	unit.add_test("matrix any rotation", matrix_any_rotation);
	unit.run();
	return 0;
}
