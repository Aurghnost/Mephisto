#include "mephisto/math/utils.hpp"

#include <cmath>

#include "mephisto/debug/unittest.hpp"

using mephisto::Unittest;
using namespace mephisto::math;

namespace {
void angle_conversion_double(Unittest& t) {
	using mephisto::math::Pi;
	t.assert(near(mephisto::math::rad(180.0), Pi));
	t.assert(near(mephisto::math::rad(90.0), Pi / 2.0));
	t.assert(near(mephisto::math::deg(Pi), 180.0));
	t.assert(near(mephisto::math::deg(Pi / 2.0), 90.0));
}

void angle_conversion_float(Unittest& t) {
	const float half_pi = static_cast<float>(mephisto::math::Pi / 2.0);
	t.assert(std::fabs(mephisto::math::rad(180.0f) - static_cast<float>(mephisto::math::Pi)) <
			 1e-5f);
	t.assert(std::fabs(mephisto::math::deg(half_pi) - 90.0f) < 1e-4f);
}

void modulo_behavior(Unittest& t) {
	t.assert(near(mephisto::math::modulo(7.0, 3.0), 1.0));
	t.assert(near(mephisto::math::modulo(12.0, 4.0), 0.0));
}

void min_max_templates(Unittest& t) {
	t.assert(mephisto::math::min(3, 5) == 3);
	t.assert(mephisto::math::max(3, 5) == 5);
	t.assert(near(mephisto::math::min(2.5, 1.5), 1.5));
	t.assert(near(mephisto::math::max(2.5, 1.5), 2.5));
}
}  // namespace

int main(int argc, char* argv[]) {
	Unittest unit;
	unit.add_test("angle conversion (double)", angle_conversion_double);
	unit.add_test("angle conversion (float)", angle_conversion_float);
	unit.add_test("modulo", modulo_behavior);
	unit.add_test("min and max", min_max_templates);
	unit.run();
	return 0;
}
