#include "lab_m1/teme/tema2/utils/primitive.h"

namespace tema2 {
	void initCube(Mesh* mesh, vec3 color) {
		vector<VertexFormat> vertices
		{
			VertexFormat(glm::vec3(-0.5, 0,  0.5), color),
			VertexFormat(glm::vec3(0.5, 0,  0.5), color),
			VertexFormat(glm::vec3(-0.5, 1,  0.5), color),
			VertexFormat(glm::vec3(0.5, 1,  0.5), color),
			VertexFormat(glm::vec3(-0.5, 0,  -0.5), color),
			VertexFormat(glm::vec3(0.5, 0,  -0.5), color),
			VertexFormat(glm::vec3(-0.5, 1,  -0.5), color),
			VertexFormat(glm::vec3(0.5, 1,  -0.5), color),
		};

		vector<unsigned int> indices =
		{
			0, 1, 2,
			1, 3, 2,
			2, 3, 7,
			2, 7, 6,
			1, 7, 3,
			1, 5, 7,
			6, 7, 4,
			7, 5, 4,
			0, 4, 1,
			1, 4, 5,
			2, 6, 4,
			0, 2, 4
		};

		mesh->ClearData();
		mesh->InitFromData(vertices, indices);
	}

	void initCone(Mesh* mesh, vec3 color) {
		vector<VertexFormat> vertices;
		vector<unsigned int> indices;
		float resolution = 100;
		vertices.push_back(VertexFormat(glm::vec3(0, 0, 0), color));
		vertices.push_back(VertexFormat(glm::vec3(0, 1, 0), color));
		float step = 2 * M_PI / resolution;
		for (int i = 0; i < resolution; i++) {
			vertices.push_back(VertexFormat(glm::vec3(0.5 * cos(step * i), 0, 0.5 * sin(step * i)), color));
		}
		for (int i = 2; i <= resolution; i++) {
			indices.push_back(0);
			indices.push_back(i);
			indices.push_back(i + 1);
			indices.push_back(1);
			indices.push_back(i);
			indices.push_back(i + 1);
		}
		indices.push_back(0);
		indices.push_back(resolution + 1);
		indices.push_back(2);

		indices.push_back(1);
		indices.push_back(resolution + 1);
		indices.push_back(2);
		mesh->ClearData();
		mesh->InitFromData(vertices, indices);
	}

	void initCylinder(Mesh* mesh, vec3 color) {
		vector<VertexFormat> vertices;
		vector<unsigned int> indices;
		float resolution = 100;
		vertices.push_back(VertexFormat(glm::vec3(0, 0, 0), color));
		vertices.push_back(VertexFormat(glm::vec3(0, 1, 0), color));
		float step = 2 * M_PI / resolution;
		for (int i = 0; i < resolution; i++) {
			vertices.push_back(VertexFormat(glm::vec3(cos(step * i), 0, sin(step * i)), color));
			vertices.push_back(VertexFormat(glm::vec3(cos(step * i), 1, sin(step * i)), color));
		}
		for (int i = 1; i < 2 * resolution; i += 2) {
			indices.push_back(0);
			indices.push_back(i + 1);
			indices.push_back(i + 3);

			indices.push_back(1);
			indices.push_back(i + 2);
			indices.push_back(i + 4);

			indices.push_back(i + 2);
			indices.push_back(i + 1);
			indices.push_back(i + 3);

			indices.push_back(i + 2);
			indices.push_back(i + 3);
			indices.push_back(i + 4);
		}
		
		indices.push_back(0);
		indices.push_back(2 * resolution);
		indices.push_back(2);

		indices.push_back(1);
		indices.push_back(2 * resolution + 1);
		indices.push_back(3);

		indices.push_back(2 * resolution + 1);
		indices.push_back(2 * resolution);
		indices.push_back(2);

		indices.push_back(2 * resolution + 1);
		indices.push_back(2);
		indices.push_back(3);

		mesh->ClearData();
		mesh->InitFromData(vertices, indices);
	}
}
