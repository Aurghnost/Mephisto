#ifndef _MEPHISTO_MATH_QUATERNION_H_INCLUDED
#define _MEPHISTO_MATH_QUATERNION_H_INCLUDED

#include <math.h>

#include "mephisto/math/utils.hpp"
#include "mephisto/math/vector.hpp"

namespace mephisto {
namespace math {
struct Quaternion : Vector<4> {
	Quaternion();
	Quaternion(const Vector<4>& v);
	Quaternion(float w, float i, float j, float k);

	Quaternion(float angle, Vector<3> axis);

	//! Quaternion's conjugate (inverted Imaginary part)
	Quaternion conjugate() const;

	//! Real part
	float scalar() const;

	//! Imaginary part
	Vector<3> vector() const;

	Quaternion operator*(const Quaternion& other) const;

	//! Quaternion representing a rotation around X axis
	static Quaternion rotation_x(float angle);

	//! Quaternion representing a rotation around Y axis
	static Quaternion rotation_y(float angle);

	//! Quaternion representing a rotation around Z axis
	static Quaternion rotation_z(float angle);
};
}  // namespace math
}  // namespace mephisto

#endif
