#ifndef _MEPHISTO_MODEL_H_INCLUDED
#define _MEPHISTO_MODEL_H_INCLUDED

// Cpp libraries
#include <iostream>
#include <fstream>
#include <vector>
#include <stdlib.h>
#include <map>

// C libraries
#include <sys/mman.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

// Mlibraries
#include "mephisto/mesh/mesh.hpp"
#include "mephisto/image/image.hpp"
#include "mephisto/mesh/vertex.hpp"
#include "mephisto/math/vector.hpp"

namespace mephisto {
	class Model
	{
	public:
		Model();
		Model(const char* filename);
		~Model() = default;

		const Mesh mesh() { return _mesh; }
	private:
		Mesh _mesh;
		std::vector<Material> _materials;
		math::Vector<6> _aabb_box;

		void load_obj(const char * filename);
	};
}

#endif
