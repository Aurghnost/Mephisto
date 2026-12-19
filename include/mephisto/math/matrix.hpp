#ifndef _MEPHISTO_MATH_MATRIX_H_INCLUDED
#define _MEPHISTO_MATH_MATRIX_H_INCLUDED

#include <math.h>

#include <iostream>

#include "mephisto/math/quaternion.hpp"
#include "mephisto/math/utils.hpp"
#include "mephisto/math/vector.hpp"

namespace mephisto {

namespace math {
static constexpr Vector<3> Ex{1.0, 0.0, 0.0};
static constexpr Vector<3> Ey{0.0, -1.0, 0.0};
static constexpr Vector<3> Ez{1.0, 0.0, -1.0};
template <uint32_t N>
struct Matrix {
	float data[N * N];
	Matrix() : data(0) {};
	Matrix(const Matrix& other) = default;
	float& operator()(uint32_t i, uint32_t j) { return data[i * N + j]; }

	float get(uint32_t i, uint32_t j) const { return data[i * N + j]; }

	/**
	 * Matrix multiplication operator.
	 * The used algorithm is the naïve one, faster on matrix with few dimensions
	 * @complexity O(N^3)
	 */
	Matrix<N> operator*(const Matrix& other) {
		Matrix<N> m;
		for (unsigned i = 0; i < N; i++) {
			for (unsigned j = 0; j < N; j++) {
				float s = 0.f;
				for (unsigned k = 0; k < N; k++) {
					s += (*this)(i, k) * other.get(k, j);
				}
				m(i, j) = s;
			}
		}
		return m;
	}

	bool operator==(const Matrix<N>& other) const {
		bool eq = true;
		for (unsigned i = 0; i < N; i++) {
			for (unsigned j = 0; j < N; j++) {
				eq = eq && get(i, j) == other.get(i, j);
			}
		}
		return eq;
	}
	
	bool operator<=>(const Matrix<N>& other) const {
		bool eq = true;
		for (unsigned i = 0; i < N; i++) {
			for (unsigned j = 0; j < N; j++) {
				eq = eq && near(get(i, j), other.get(i, j));
			}
		}
		return eq;
	}

	/**
	 * Transposes this.
	 */
	void transpose() {
		for (unsigned i = 0; i < N; i++) {
			for (unsigned j = 0; j < i; j++) {
				float tmp = get(i, j);
				(*this)(i, j) = get(j, i);
				(*this)(j, i) = tmp;
			}
		}
	}

	/**
	 * Computes the transposed matrix of this.
	 * @return the transposed matrix
	 */
	Matrix<N> transposed() const {
		Matrix<N> m;
		for (unsigned i = 0; i < N; i++) {
			for (unsigned j = 0; j < N; j++) {
				m(i, j) = get(j, i);
			}
		}
		return m;
	}

	/**
	 * Computes I_N the identity matrix with dimension N
	 */
	static Matrix<N> identity() {
		Matrix<N> m;
		for (unsigned i = 0; i < N; i++) {
			for (unsigned j = 0; j < N; j++) {
				m(i, j) = (i == j) ? 1. : 0.;
			}
		}
		return m;
	}
	operator void*() { return (void*)data; }
};

template <uint32_t N>
std::ostream& operator<<(std::ostream& out, Matrix<N> m) {
	for (unsigned i = 0; i < N; i++) {
		out << "[";
		for (unsigned j = 0; j < N; j++) {
			out << m(i, j) << ", ";
		}
		out << "]" << std::endl;
	}
	return out;
}

Matrix<4> translation(const Vector<3> v);

/**
 * Computes a perspective projection matrix.
 * @param fov_y Field of view
 * @param aspect_ratio Ratio of width/height
 * @param near Minimum distance of objects close to the camera to be display
 */
Matrix<4> perspective(float fov_y, float aspect_ratio, float near);

/**
 * Computes a scale matrix.
 */
Matrix<4> scale(float x, float y, float z);
Matrix<4> scale(const Vector<3> v);

/**
 * Computes a camera view matrix where :
 * @param[in] eye Is the camera position
 * @param[in] at Is the point position to look at
 * @param[in] up Is the camera orientation, should never be parallel to (position - eye)
 */
Matrix<4> look_at(const Vector<3> eye, const Vector<3> at, const Vector<3> up);

/**
 * Computes a camera view matrix where :
 * @param[in] eye Is the camera position
 * @param[in] direction Is the direction vector to look toward
 * @param[in] up Is the camera orientation, should never be parallel to (position - eye)
 */
Matrix<4> look_toward(const Vector<3> eye, const Vector<3> direction, const Vector<3> up);

/**
 * Computes a rotation matrix around a given axis
 * @param angle Angle of the rotation
 * @param[in] axis Axis around which the rotation is made
 */
Matrix<4> rotation(float angle, const Vector<3> axis);

/**
 * Computes a rotation matrix from a quaternion
 */
Matrix<4> rotation(const Quaternion& q);
}  // namespace math
}  // namespace mephisto

#endif
