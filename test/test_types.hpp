#ifndef _TEST_TYPES_H_INCLUDED
#define _TEST_TYPES_H_INCLUDED

/**
 * Test Data structure with 3 integers
 */
struct TestDS {
	TestDS() : x(0), y(0), z(0) {}
	TestDS(int x, int y, int z) : x(x), y(y), z(z) {}
	bool operator==(TestDS other) {
		return x == other.x && y == other.y && z == other.z;
	}
	friend std::ostream& operator<<(std::ostream & out, const TestDS& t);
	int x;
	int y;
	int z;
};
	
std::ostream& operator<<(std::ostream & out, const TestDS& t) {
	out << "(" << t.x << "," << t.y << "," << t.z << ")";
	return out;
}

/**
 * Test Data structure with multiples types
 */
struct TestDS2 {
	TestDS2() : x(0), y(0.), z(0.), s("") {}
	TestDS2(int x, float y, double z, const char * s) : x(x), y(y), z(z), s(s) {}
	bool operator==(TestDS2 other) {
		return x == other.x && y == other.y && z == other.z && s == other.s;
	}
	int x;
	float y;
	double z;
	const char * s;
};

#endif
