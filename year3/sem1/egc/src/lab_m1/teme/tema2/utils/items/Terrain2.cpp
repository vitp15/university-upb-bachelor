#include "lab_m1/teme/tema2/utils/headers/Terrain.h"

using namespace std;

namespace tema2 {
	Terrain::Terrain(float x_min, float x_max, float z_min, float z_max, float x_resolution, float z_resolution)
		: x_min(x_min), x_max(x_max), z_min(z_min), z_max(z_max), x_resolution(x_resolution), z_resolution(z_resolution) {
		vector<VertexFormat> vertices;
		vector<unsigned int> indices;

		float x_step = (x_max - x_min) / x_resolution;
		float z_step = (z_max - z_min) / z_resolution;
		for (int i = 0; i <= x_resolution; i++) {
			for (int j = 0; j <= z_resolution; j++) {
				float x = x_min + i * x_step;
				float z = z_min + j * z_step;
				vertices.push_back(VertexFormat(glm::vec3(x, 0, z), glm::vec3(1, 1, 1)));
			}
		}

		for (int i = 0; i + z_resolution + 2 < (z_resolution + 1) * (x_resolution + 1); i++) {
			indices.push_back(i);
			indices.push_back(i + z_resolution + 1);
			indices.push_back(i + 1);
			indices.push_back(i + 1);
			indices.push_back(i + z_resolution + 1);
			indices.push_back(i + z_resolution + 2);
		}

		mesh = new Mesh("terrain");
		mesh->InitFromData(vertices, indices);
	}

	void Terrain::getCorners(float& x_min, float& x_max, float& z_min, float& z_max) {
		x_min = this->x_min;
		x_max = this->x_max;
		z_min = this->z_min;
		z_max = this->z_max;
	}

	Terrain::~Terrain() {
	}

	Mesh* Terrain::getMesh() {
		return mesh;
	}
}
