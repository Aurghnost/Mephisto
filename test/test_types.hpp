#ifndef _TEST_TYPES_H_INCLUDED
#define _TEST_TYPES_H_INCLUDED

struct TestDS {
	TestDS() : x(0), y(0), z(0) {}
	TestDS(int x, int y, int z) : x(x), y(y), z(z) {}
	bool operator==(TestDS other) {
		return x == other.x && y == other.y && z == other.z;
	}
	int x;
	int y;
	int z;
};

#endif
