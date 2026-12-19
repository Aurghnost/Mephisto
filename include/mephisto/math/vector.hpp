
#ifndef _MEPHISTO_MATH_VECTOR_H_INCLUDED
#define _MEPHISTO_MATH_VECTOR_H_INCLUDED

#include <math.h>

#include <algorithm>
#include <initializer_list>
#include <iostream>

namespace mephisto {
namespace math {
template <uint32_t N>
struct Vector {
	std::array<float, N> data;
	Vector() = default;
	constexpr Vector(std::initializer_list<float> values) {
		std::ranges::copy(values, data.begin());
	}
	float& operator[](uint32_t i) { return data[i]; }

	float get(uint32_t i) const { return data[i]; }

	/**
	 * Euclidean distance using norm 2
	 */
	float distance_norm2() const { return sqrt(dot(*this)); }

	/**
	 * Normalize the vector according to norm 2.
	 * Makes it's length equal to 1.f
	 */
	void normalize() {
		float norm = distance_norm2();
		for (unsigned i = 0; i < N; i++) {
			data[i] /= norm;
		}
	}

	bool operator==(const Vector<N>& other) const {
		bool eq = true;
		for (unsigned i = 0; i < N; i++) {
			eq = eq && get(i) == other.get(i);
		}
		return eq;
	}

	/**
	 * @returns Normalized vector of this
	 */
	Vector<N> normalized() const {
		Vector<N> v;
		float norm = distance_norm2();
		for (unsigned i = 0; i < N; i++) {
			v[i] = data[i] / norm;
		}
		return v;
	}

	Vector<N> operator-(const Vector<N>& other) const {
		Vector<N> v;
		for (unsigned i = 0; i < N; i++) {
			v[i] = data[i] - other.get(i);
		}
		return v;
	}

	Vector<N> operator+(const Vector<N>& other) const {
		Vector<N> v;
		for (unsigned i = 0; i < N; i++) {
			v[i] = data[i] + other.get(i);
		}
		return v;
	}

	Vector<N> operator-() const {
		Vector<N> v;
		for (unsigned i = 0; i < N; i++) {
			v[i] = -data[i];
		}
		return v;
	}

	void operator+=(const Vector<N>& other) {
		for (unsigned i = 0; i < N; i++) {
			data[i] += other.get(i);
		}
	}
	
	void operator/=(float f) {
		for (unsigned i = 0; i < N; i++) {
			data[i] /= f;
		}
	}

	void operator*=(float f) {
		for (unsigned i = 0; i < N; i++) {
			data[i] *= f;
		}
	}

	Vector<N> operator*(float f) const {
		Vector<N> v;
		for (unsigned i = 0; i < N; i++) {
			v[i] = f * data[i];
		}
		return v;
	}

	//! Computes the dot product of two vectors
	float dot(const Vector<N>& other) const {
		float v;
		for (unsigned i = 0; i < N; i++) {
			v += data[i] * other.get(i);
		}
		return v;
	}

	//! Computes the cross product of two vectors
	Vector<3> cross(const Vector<3>& other) const {
		return Vector<3>{other.get(2) * data[1] - other.get(1) * data[2],
						 other.get(0) * data[2] - other.get(2) * data[0],
						 other.get(1) * data[0] - other.get(0) * data[1]};
	}
};

template <uint32_t N>
Vector<N> operator*(float f, const Vector<N>& v) {
	Vector<N> out;
	for (unsigned i = 0; i < N; i++) {
		out[i] = f * v.get(i);
	}
	return out;
}

template <uint32_t N>
std::ostream& operator<<(std::ostream& out, Vector<N> v) {
	out << "[";
	for (unsigned j = 0; j < N; j++) {
		out << v[j] << ", ";
	}
	out << "]";
	return out;
}

}  // namespace math
}  // namespace mephisto

template <uint32_t N>
struct std::hash<mephisto::math::Vector<N>> {
	std::size_t operator()(const mephisto::math::Vector<N>& vect) const noexcept {
		std::size_t seed = 0;
        auto combine = [&seed](std::size_t h) {
            seed ^= h + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        };
		std::hash<float> hasher_f{};
		for (uint32_t i = 0; i < N; i++) {
			combine(hasher_f(vect.get(i)));
		}
		return seed;
	}
};

#endif
