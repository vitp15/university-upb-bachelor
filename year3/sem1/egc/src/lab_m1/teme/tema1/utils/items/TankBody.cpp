#include "lab_m1/teme/tema1/utils/headers/Tank.h"
#include "components/simple_scene.h"

TankBody::TankBody(float circle_resolution)
	: circle_resolution(circle_resolution) {
	mesh = new Mesh("tank_body");
	down_body_color = glm::vec3(0, 0, 0);
	body_color = glm::vec3(1, 1, 1);
	updateMesh();
}

TankBody::~TankBody() {
}

void TankBody::setColors(glm::vec3 down_body_color, glm::vec3 body_color) {
	setDownBodyColor(down_body_color);
	setBodyColor(body_color);
	updateMesh();
}

void TankBody::setDownBodyColor(glm::vec3 color) {
	down_body_color = color;
	updateMesh();
}

void TankBody::setBodyColor(glm::vec3 color) {
	body_color = color;
	updateMesh();
}

void TankBody::updateMesh() const {
	vector<VertexFormat> vertices = {
		VertexFormat(glm::vec3(-4, 0, 0), down_body_color),
		VertexFormat(glm::vec3(4, 0, 0), down_body_color),
		VertexFormat(glm::vec3(6, 2, 0), down_body_color),
		VertexFormat(glm::vec3(-6, 2, 0), down_body_color),
		VertexFormat(glm::vec3(-8, 2, 0), body_color),
		VertexFormat(glm::vec3(8, 2, 0), body_color),
		VertexFormat(glm::vec3(6, 5, 0), body_color),
		VertexFormat(glm::vec3(-6, 5, 0), body_color)
	};
	vector<unsigned int> indices = {
		0, 1, 3,
		1, 2, 3,
		4, 5, 7,
		7, 5, 6
	};
	float scale = 6;
	float step = scale / circle_resolution;
	for (int i = 0; i <= circle_resolution; i++) {
		float x = 3 * cos(i * step / scale * M_PI);
		float y = 3 * sin(i * step / scale * M_PI) + 5;
		vertices.push_back(VertexFormat(glm::vec3(x, y, 0), body_color));
		vertices.push_back(VertexFormat(glm::vec3(x, 5, 0), body_color));
	}
	for (int i = 4; i < circle_resolution + 8; i++) {
		indices.push_back(2 * i);
		indices.push_back(2 * i + 1);
		indices.push_back(2 * i + 3);
		indices.push_back(2 * i);
		indices.push_back(2 * i + 3);
		indices.push_back(2 * i + 2);
	}
	mesh->ClearData();
	mesh->InitFromData(vertices, indices);
}

Mesh* TankBody::getMesh() {
	return mesh;
}

TankBodyDecoratedDisk::TankBodyDecoratedDisk(float circle_resolution)
	: TankBody(circle_resolution) {
	updateMesh();
}

void TankBodyDecoratedDisk::updateMesh() const {
	vector<VertexFormat> vertices = {
		VertexFormat(glm::vec3(-4, 0, 0), down_body_color),
		VertexFormat(glm::vec3(4, 0, 0), down_body_color),
		VertexFormat(glm::vec3(6, 2, 0), down_body_color),
		VertexFormat(glm::vec3(-6, 2, 0), down_body_color),
		VertexFormat(glm::vec3(-8, 2, 0), body_color),
		VertexFormat(glm::vec3(8, 2, 0), body_color),
		VertexFormat(glm::vec3(6, 5, 0), body_color),
		VertexFormat(glm::vec3(-6, 5, 0), body_color)
	};
	vector<unsigned int> indices = {
		0, 1, 3,
		1, 2, 3,
		4, 5, 7,
		7, 5, 6
	};
	float scale = 6;
	float step = scale / circle_resolution;
	for (int i = 0; i <= circle_resolution; i++) {
		// full shit of formula don't use it in real life (but with this parameters it looks fine:)
		float x = 3 * cos(i * step * M_PI);
		float y = 3 * sin(i * step * M_PI) + 5;
		vertices.push_back(VertexFormat(glm::vec3(x, y, 0), body_color));
		vertices.push_back(VertexFormat(glm::vec3(x, 5, 0), body_color));
	}
	for (int i = 4; i < circle_resolution + 8; i++) {
		indices.push_back(2 * i);
		indices.push_back(2 * i + 1);
		indices.push_back(2 * i + 3);
		indices.push_back(2 * i);
		indices.push_back(2 * i + 3);
		indices.push_back(2 * i + 2);
	}
	mesh->ClearData();
	mesh->InitFromData(vertices, indices);
}
