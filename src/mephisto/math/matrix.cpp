#include "mephisto/math/matrix.hpp"

using namespace mephisto;
using namespace math;

Matrix<4> mephisto::math::perspective(float fov_y, float aspect_ratio, float near) {
	float angle = tan(-fov_y / 2);

	float r = near * angle;
	float t = r / aspect_ratio;

	Matrix<4> m;
	m(0, 0) = near / r;
	m(1, 1) = near / t;
	m(2, 2) = -1;
	m(3, 2) = -2 * near;
	m(2, 3) = -1;
	return m;
}

Matrix<4> mephisto::math::translation(const Vector<3> v) {
	Matrix<4> m = Matrix<4>::identity();
	m(3, 0) = v.get(0);
	m(3, 1) = v.get(1);
	m(3, 2) = v.get(2);
	return m;
}

Matrix<4> mephisto::math::look_at(const Vector<3> eye, const Vector<3> at, const Vector<3> ref_up) {
	Vector<3> dir = (eye - at).normalized();

	Vector<3> right = dir.cross(ref_up).normalized();
	Vector<3> up = right.cross(dir).normalized();

	Matrix<4> view;
	view(0, 0) = -right[0];
	view(1, 0) = -right[1];
	view(2, 0) = -right[2];
	view(3, 0) = right.dot(eye);
	view(0, 1) = up[0];
	view(1, 1) = up[1];
	view(2, 1) = up[2];
	view(3, 1) = -up.dot(eye);
	view(0, 2) = dir[0];
	view(1, 2) = dir[1];
	view(2, 2) = dir[2];
	view(3, 2) = -dir.dot(eye);
	view(3, 3) = 1.f;
	return view;
}

Matrix<4> mephisto::math::look_toward(const Vector<3> eye, const Vector<3> direction,
									  const Vector<3> up) {
	return look_at(eye, eye + direction, up);
}

Matrix<4> mephisto::math::rotation(float angle, const Vector<3> axis) {
	return rotation(Quaternion(angle, axis));
}

Matrix<4> mephisto::math::rotation(const Quaternion& q) {
	const Quaternion qn = q.normalized();

	float w = qn.scalar();
	float x = qn.get(0);
	float y = qn.get(1);
	float z = qn.get(2);
	float x2 = x * x;
	float y2 = y * y;
	float z2 = z * z;
	float wy = w * y;
	float wx = w * x;
	float wz = w * z;
	float xy = x * y;
	float xz = x * z;
	float yz = y * z;
	Matrix<4> m = Matrix<4>::identity();
	m(3, 3) = 1.;
	m(0, 0) = 1 - 2 * (y2 + z2);
	m(1, 1) = 1 - 2 * (x2 + z2);
	m(2, 2) = 1 - 2 * (x2 + y2);
	m(1, 0) = 2 * (xy + wz);
	m(0, 1) = 2 * (xy - wz);
	m(2, 0) = 2 * (xz - wy);
	m(0, 2) = 2 * (xz + wy);
	m(1, 2) = 2 * (yz - wx);
	m(2, 1) = 2 * (yz + wx);
	return m;
}

Matrix<4> mephisto::math::scale(float x, float y, float z) {
	Matrix<4> m;
	m(0, 0) = x;
	m(1, 1) = y;
	m(2, 2) = z;
	m(3, 3) = 1.f;
	return m;
}
Matrix<4> mephisto::math::scale(const Vector<3> v) { return scale(v.get(0), v.get(1), v.get(2)); }
