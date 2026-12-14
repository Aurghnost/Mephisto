#ifndef _MEPHISTO_MATH_UTILS_H_INCLUDED
#define _MEPHISTO_MATH_UTILS_H_INCLUDED

#include <cmath>

namespace mephisto {
namespace math {
static const double Pi =
	3.141592653589793238462643383279502884197169399375105820974944592307816406286208998628034825342117067982148086513282306647;

//! Converts an angle in degree to an angle in radians
double rad(double angle);

//! Converts an angle in degree to an angle in radians
float rad(float angle);

//! Converts an angle in radians to an angle in degree
double deg(double angle);

//! Converts an angle in radians to an angle in degree
float deg(float angle);

double modulo(double a, double b);

template <typename T>
T max(T a, T b) {
	return (a > b) ? a : b;
}

template <typename T>
T min(T a, T b) {
	return (a < b) ? a : b;
}

bool near(double a, double b, double eps = 1e-9);
bool near(float a, float b, float eps = (float)1e-6);
}  // namespace math
}  // namespace mephisto
#endif
