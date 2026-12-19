#include "mephisto/model/model.hpp"
#include "mephisto/model/formats/obj.hpp"

#include <vector>

using namespace mephisto; 
using namespace math;

inline unsigned int fast_atoi(const char *p) {
	if (!*p) return -1;
	unsigned int x = 0;
	while (x = (x*10) + (*(p++) - '0'), *p != '\0');
	return x;
}

/*
 * compute_line_indices use a FSM to handle "f" OBJ lines parsing with 3 states:
 * - READING_INDICE: reads reference indices to vertex, normals and UV
 * - INTER_INDICE: handles optional references
 * - INTER_VERTEX: handles parsing of multiple vertices
 */
unsigned compute_line_indices(char *line, std::vector<int> &all_indices) {
	enum line_state_t : uint8_t {
		READING_INDICE,
		INTER_INDICE,
		INTER_VERTEX
	};

	unsigned nb_vertices = 0;
	std::array<int, 3> vertex_indices;
	uint8_t indice_type = 0;

	while (*line < '0' || *line > '9') { line++; }

	line_state_t state = READING_INDICE;
	while (*line) {
		switch (state) {
			case READING_INDICE: {
				uint8_t last = 0;
				char indice_str[10];
				while (*line >= '0' && *line <= '9') {
					indice_str[last++] = *line++;
				}
				indice_str[last] = 0;
				vertex_indices[indice_type++] = fast_atoi(indice_str);
				if (*line == '/') {
					state = INTER_INDICE;
				} else {
					state = INTER_VERTEX;

					all_indices.push_back(vertex_indices[0]);
					all_indices.push_back(vertex_indices[1]);
					all_indices.push_back(vertex_indices[2]);
					vertex_indices[0] = 0;
					vertex_indices[1] = 0;
					vertex_indices[2] = 0;
					indice_type = 0;
					nb_vertices++;
				}
				line++;
			}
				break;
			case INTER_INDICE:
				if (*line >= '0' && *line <= '9') {
					state = READING_INDICE;
				} else {
					vertex_indices[indice_type++] = -1;
					line++;
					state = (*line == '/') ? INTER_INDICE : INTER_VERTEX;
				}
				break;
			case INTER_VERTEX:
				if (*line >= '0' && *line <= '9') {
					state = READING_INDICE;
				} else {
					line++;
				}
				break;
		}
	}
	
	return nb_vertices;
}

// TODO: use a FSM to make implementation more flexible and add all OBJ features
void Model::load_obj(const char * filename) {
	FILE* obj_file = fopen(filename, "r+");
	if (obj_file  == nullptr) {
		throw std::runtime_error("Error opening Wavefront OBJ model file.");
	}	
	
	char buffer[100];
	char *line = nullptr;
	std::size_t len = 0;
	
	std::vector<math::Vector<3>> uv;
	std::vector<math::Vector<3>> geometric_vertices;
	std::vector<math::Vector<3>> vertex_normals;

	while (fscanf(obj_file, "%s", buffer) > 0){
		if (buffer[0] == 'v') {
			Vector<3> coords;
			float option;
			switch (buffer[1]) {
			case 't':
				if (!(fscanf(obj_file , "%f %f", &coords[0], &coords[1]) > 0)) {
					goto end;
				}
				uv.push_back(coords);
				break;
			case 'n':	
				if (!(fscanf(obj_file , "%f %f %f", &coords[0], &coords[1], &coords[2]) > 0)) {
					goto end;
				}
				vertex_normals.push_back(coords);
				break;
			case 0:
			default:
				if (!(fscanf(obj_file , "%f %f %f", &coords[0], &coords[1], &coords[2]) > 0)) {
					goto end;
				}
				if (fscanf(obj_file , "%f", &option)) {
					coords /= option;
				}
				geometric_vertices.push_back(coords);
				break;
			}
		} else if (buffer[0] == 'f') {	
			std::vector<int> all_indices;
			std::size_t nb_read = getline(&line, &len, obj_file);
			if ((signed)nb_read == -1) {
				throw std::runtime_error("Error reading face line in Wavefront OBJ file format.");
			}

			unsigned nb_vertices = compute_line_indices(line, all_indices);

			std::vector<Vertex> vertices;
			vertices.resize(nb_vertices);
			bool all_valid_normal = true;
			for (unsigned int i = 0; i < vertices.size(); i++) {
				std::array<int, 3> vertex_indices{all_indices[i * 3], all_indices[i * 3 + 1], all_indices[i * 3 + 2]};

				int32_t position_indice = vertex_indices[0];
				int32_t uv_indice = vertex_indices[1];
				int32_t normal_indice = vertex_indices[2];

				if (position_indice > 0) {
					vertices[i].position = geometric_vertices[position_indice-1];	
				} else if (position_indice < 0) {
					vertices[i].position = geometric_vertices[geometric_vertices.size() - position_indice];
				} else {
					throw std::runtime_error("Missing vertex Wavefront OBJ file format.");
				}

				_aabb_box[0] = (vertices[i].position[0] < _aabb_box[0]) ? vertices[i].position[0] : _aabb_box[0];
				_aabb_box[1] = (vertices[i].position[0] > _aabb_box[1]) ? vertices[i].position[0] : _aabb_box[1];
				_aabb_box[2] = (vertices[i].position[1] < _aabb_box[2]) ? vertices[i].position[1] : _aabb_box[2];
				_aabb_box[3] = (vertices[i].position[1] > _aabb_box[3]) ? vertices[i].position[1] : _aabb_box[3];
				_aabb_box[4] = (vertices[i].position[2] < _aabb_box[4]) ? vertices[i].position[2] : _aabb_box[4];
				_aabb_box[5] = (vertices[i].position[2] > _aabb_box[5]) ? vertices[i].position[2] : _aabb_box[5];

				if (all_valid_normal) {
					if (normal_indice > 0) {
						vertices[i].normal = vertex_normals[normal_indice-1];
					} else if (normal_indice < 0) {
						vertices[i].normal = vertex_normals[vertex_normals.size() - normal_indice];
					} else {
						all_valid_normal = false;
					}
				}
				if (uv_indice > 0) {
					vertices[i].uv[0] = uv[uv_indice-1][0];
					vertices[i].uv[1] = uv[uv_indice-1][1];
				} else if (uv_indice < 0) {
					vertices[i].uv[0] = uv[uv.size() - uv_indice][0];
					vertices[i].uv[1] = uv[uv.size() - uv_indice][1];	
				} else {
					vertices[i].uv[0] = 0.0;
					vertices[i].uv[1] = 0.0;
				}
			}
			if (!all_valid_normal) {
				Vector<3> b = vertices[1].position - vertices[0].position;
				Vector<3> c = vertices[2].position - vertices[0].position;
				Vector<3> n = b.cross(c);
				for (unsigned int i = 0; i < 4; i++) {
					vertices[i].normal = n;
				}
			}

			Vector<3> edge1{vertices[1].position[0] - vertices[0].position[0], vertices[1].position[1] - vertices[0].position[1], vertices[1].position[2] - vertices[0].position[2]};
			Vector<3> edge2{vertices[2].position[0] - vertices[0].position[0], vertices[2].position[1] - vertices[0].position[1], vertices[2].position[2] - vertices[0].position[2]};
			Vector<2> delta_uv1{vertices[1].uv[0] - vertices[0].uv[0], vertices[1].uv[1] - vertices[0].uv[1]};
			Vector<2> delta_uv2{vertices[2].uv[0] - vertices[0].uv[0], vertices[2].uv[1] - vertices[0].uv[1]};

			float det_inverse = (float)1.0/(delta_uv1[0] * delta_uv2[1] - delta_uv2[0] * delta_uv1[1]);
			Vector<3> tangent;
			Vector<3> bitangent;
			tangent[0] = det_inverse * (delta_uv2[1] * edge1[0] - delta_uv1[1] * edge2[0]);
			tangent[1] = det_inverse * (delta_uv2[1] * edge1[1] - delta_uv1[1] * edge2[1]);
			tangent[2] = det_inverse * (delta_uv2[1] * edge1[2] - delta_uv1[1] * edge2[2]);
			bitangent[0] = det_inverse * (-delta_uv2[0] * edge1[0] + delta_uv1[0] * edge2[0]);
			bitangent[1] = det_inverse * (-delta_uv2[0] * edge1[1] + delta_uv1[0] * edge2[1]);
			bitangent[2] = det_inverse * (-delta_uv2[0] * edge1[2] + delta_uv1[0] * edge2[2]);

			for (unsigned int i = 0; i < vertices.size(); i++) {
				vertices[i].tangent[0] = tangent[0];
				vertices[i].tangent[1] = tangent[1];
				vertices[i].tangent[2] = tangent[2];
				vertices[i].bitangent[0] = bitangent[0];
				vertices[i].bitangent[1] = bitangent[1];
				vertices[i].bitangent[2] = bitangent[2];
			}

			for (auto v : vertices) {
				auto indice = _mesh.add_vertex(v);
				_mesh.add_indice(indice);
			}
		}
	}

end:
	if (line != nullptr)
		free(line);
	if (fclose(obj_file ) == EOF) {
		throw std::runtime_error("Error closing Wavefront OBJ model file.");
	}
}
