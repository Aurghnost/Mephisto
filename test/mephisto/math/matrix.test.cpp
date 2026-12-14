#include "mephisto/math/matrix.hpp"

#include <cmath>

#include "mephisto/test/unittest.hpp"

using mephisto::Unittest;
using mephisto::math::Matrix;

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
}  // namespace

int main(int argc, char* argv[]) {
	Unittest unit;
	unit.add_test("matrix identity", matrix_identity);
	unit.add_test("matrix element access", matrix_element_access);
	unit.add_test("matrix multiplication", matrix_multiplication);
	unit.add_test("matrix transpose", matrix_transpose);
	unit.run();
	return 0;
}
