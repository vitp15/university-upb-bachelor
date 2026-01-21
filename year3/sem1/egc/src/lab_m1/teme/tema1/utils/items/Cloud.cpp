#include "lab_m1/teme/tema1/utils/headers/Cloud.h"
#include "components/simple_scene.h"

Cloud::Cloud(float x, float y, float start, float end, float traversal_time, float scale, glm::vec3 color)
	: x(x), y(y), start(start), end(end), traversal_time(traversal_time), scale(scale), color(color) {
	mesh = nullptr;
	resolution = 20;
	createMesh();
}

Cloud::~Cloud() {
}

Mesh* Cloud::getMesh() {
	return mesh;
}

float Cloud::getX() {
	return x;
}

float Cloud::getY() {
	return y;
}

float Cloud::getScale() {
	return scale;
}

void Cloud::update(float deltaTimeSeconds) {
	x += deltaTimeSeconds / traversal_time * (end - start);
	if (x + scale * (-3 - sqrt(7)) > end) {
		x = start - scale * 5.5;
	}
}

void Cloud::createMesh() {
	mesh = new Mesh("cloud");
	vector<VertexFormat> vertices;
	vector<unsigned int> indices;
	addCircle(vertices, indices, 0, 0, 3);
	addCircle(vertices, indices, 3, 1, 2.5);
	addCircle(vertices, indices, -3, -1, sqrt(7));
	addCircle(vertices, indices, 3, -0.5, 2);
	addCircle(vertices, indices, -2.5, 1, 2);
	mesh->ClearData();
	mesh->InitFromData(vertices, indices);
}

void Cloud::addCircle(vector<VertexFormat>& vertices, vector<unsigned int>& indices, float x_cord, float y_cord, float radius) {
	int start_idx = vertices.size();
	float step = 2 * radius / resolution;
	for (int i = 0; i <= resolution; i++) {
		float x = x_cord - radius + i * step;
		float y = sqrt(radius * radius - (x - x_cord) * (x - x_cord));
		vertices.push_back(VertexFormat(glm::vec3(x, y + y_cord, 0), color));
		vertices.push_back(VertexFormat(glm::vec3(x, -y + y_cord, 0), color));
	}
	for (int i = 0; i < resolution; i++) {
		indices.push_back(start_idx + 2 * i);
		indices.push_back(start_idx + 2 * i + 1);
		indices.push_back(start_idx + 2 * i + 3);
		indices.push_back(start_idx + 2 * i);
		indices.push_back(start_idx + 2 * i + 3);
		indices.push_back(start_idx + 2 * i + 2);
	}
}
