#ifndef _TEST_TYPES_H_INCLUDED
#define _TEST_TYPES_H_INCLUDED

#include <ostream>

/**
 * Test Data structure with 3 integers
 */
struct Transform {
	Transform() : x(0), y(0), z(0) {}
	Transform(int x, int y, int z) : x(x), y(y), z(z) {}
	bool operator==(Transform other) {
		return x == other.x && y == other.y && z == other.z;
	}
	friend std::ostream& operator<<(std::ostream & out, const Transform& t);
	int x;
	int y;
	int z;
};
	
std::ostream& operator<<(std::ostream & out, const Transform& t) {
	out << "(" << t.x << "," << t.y << "," << t.z << ")";
	return out;
}

/**
 * Test Data structure with multiples types
 */
struct Transform2 {
	Transform2() : x(0), y(0.), z(0.), s("") {}
	Transform2(int x, float y, double z, const char * s) : x(x), y(y), z(z), s(s) {}
	bool operator==(Transform2 other) {
		return x == other.x && y == other.y && z == other.z && s == other.s;
	}
	int x;
	float y;
	double z;
	const char * s;
};

#endif
