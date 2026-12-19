#include "mephisto/debug/unittest.hpp"

#include "mephisto/model/model.hpp"

unsigned compute_line_indices(char *line, std::vector<int> &all_indices);

using namespace mephisto;

void compute_face_line(Unittest& unit) {
	char line[] = "f 1/1/1 2/2/1 3/3/1\n";
	std::vector<int> all_indices;
	unsigned nb_vertices = compute_line_indices(line, all_indices);

	unit.assert(nb_vertices == 3);
	unit.assert(all_indices == std::vector<int>{1, 1, 1, 2, 2, 1, 3, 3, 1});
}

void simple_mesh_load(Unittest& unit) {
	Model model("data/models/cube/cube.obj");

	const auto& mesh = model.mesh();

	unit.assert(mesh.get_vertices().size() == 17);

	unit.assert(mesh.get_indices().size() == 36);
}

int main(int argc, char *argv[]) {
	Unittest unit;
	unit.add_test("Simple mesh", simple_mesh_load);
	unit.add_test("Compute single face line", compute_face_line);
	unit.run();
	return 0;
}


