#include "mephisto/model/model.hpp"

using namespace mephisto;

Model::Model() {

}

Model::Model(const char * filename) :
	_mesh()
{
	load_obj(filename);
}

