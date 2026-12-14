
#include "mephisto/math/utils.hpp"

using namespace mephisto;
using namespace math;

double mephisto::math::rad(double angle) { return (angle * Pi) / 180; }

double mephisto::math::deg(double angle) { return (angle * 180) / Pi; }

float mephisto::math::rad(float angle) { return (angle * (float)Pi) / 180; }

float mephisto::math::deg(float angle) { return (angle * 180) / (float)Pi; }

double mephisto::math::modulo(double a, double b) {
	unsigned k = (unsigned)(a / b);
	a -= k * b;
	return a;
}

bool mephisto::math::near(double a, double b, double eps) { return std::fabs(a - b) <= eps; }

bool mephisto::math::near(float a, float b, float eps) { return std::fabs(a - b) <= eps; }
