#include "mephisto/math/quaternion.hpp"

using namespace mephisto;
using namespace math;

Quaternion::Quaternion() : Vector<4>{0.f, 0.f, 0.f, 1.f} {}
Quaternion::Quaternion(float angle, Vector<3> axis) {
	axis.normalize();
	float c = cos(angle / 2);
	float s = sin(angle / 2);
	data[0] = axis[0] * s;
	data[1] = axis[1] * s;
	data[2] = axis[2] * s;
	data[3] = c;
}

Quaternion::Quaternion(const Vector<4>& v) : Vector<4>(v) {}

Quaternion::Quaternion(float w, float i, float j, float k) : Vector<4>{i, j, k, w} {}

Quaternion Quaternion::conjugate() const {
	return Quaternion(data[3], -data[0], -data[1], -data[2]);
}

float Quaternion::scalar() const { return data[3]; }

Vector<3> Quaternion::vector() const { return Vector<3>{data[0], data[1], data[2]}; }

Quaternion Quaternion::operator*(const Quaternion& other) const {
	float w1 = scalar();
	float w2 = other.scalar();
	math::Vector<3> v1 = vector();
	math::Vector<3> v2 = other.vector();
	const Vector<3> new_im = w1 * v2 + w2 * v1 + v1.cross(v2);
	Quaternion q(w1 * w2 - v1.dot(v2), new_im.get(0), new_im.get(1), new_im.get(2));
	return q;
}

Quaternion Quaternion::rotation_x(float angle) {
	return Quaternion(angle, Vector<3>{1.f, 0.f, 0.f});
}

Quaternion Quaternion::rotation_y(float angle) {
	return Quaternion(angle, Vector<3>{0.f, 1.f, 0.f});
}
Quaternion Quaternion::rotation_z(float angle) {
	return Quaternion(angle, Vector<3>{0.f, 0.f, 1.f});
}
