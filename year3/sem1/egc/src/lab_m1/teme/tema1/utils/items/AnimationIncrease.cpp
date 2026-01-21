#include "lab_m1/teme/tema1/utils/headers/AnimationIncrease.h"
#include "components/simple_scene.h"
#include "lab_m1/teme/tema1/utils/transform2D.h"

using namespace transform2D;

AnimationIncrease::AnimationIncrease(float x, float y, float total_time, float scale, float max_scale)
	: x(x), y(y), total_time(total_time), scale(scale), max_scale(max_scale) {
	time = 0;
	mesh = new Mesh("AnimationIncrease");
	vector<VertexFormat> vertices = {
		VertexFormat(glm::vec3(0, 0, 0), glm::vec3(1, 1, 1)),
		VertexFormat(glm::vec3(100, 0, 0), glm::vec3(1, 1, 1)),
		VertexFormat(glm::vec3(100, 100, 0), glm::vec3(1, 1, 1)),
		VertexFormat(glm::vec3(0, 100, 0), glm::vec3(1, 1, 1))
	};
	vector<unsigned int> indices = {
		0, 1, 2,
		0, 2, 3
	};
	mesh->ClearData();
	mesh->InitFromData(vertices, indices);
}

AnimationIncrease::~AnimationIncrease() {
}

void AnimationIncrease::update(float delta_time) {
	time += delta_time;
}

Mesh* AnimationIncrease::getMesh() {
	if (time <= total_time) {
		return mesh;
	} else {
		return nullptr;
	}
}

glm::mat3 AnimationIncrease::getAnimMatrix() {
	glm::mat3 modelMatrix = glm::mat3(1);
	modelMatrix *= Translate(x, y);
	float curr_scale = (time / total_time) * (max_scale - scale) + scale;
	modelMatrix *= Scale(curr_scale, curr_scale);
	return modelMatrix;
}

ProjectileColision::ProjectileColision(float x, float y, float total_time, float scale, float max_scale, glm::vec3 insideColor, glm::vec3 outsideColor)
	: AnimationIncrease(x, y, total_time, scale, max_scale) {
	resolution = 20;
	vector<VertexFormat> vertices;
	vector<unsigned int> indices;
	vertices.push_back(VertexFormat(glm::vec3(0, 0, 0), insideColor));
	float step = 2 * M_PI / resolution;
	for (int i = 0; i < resolution; i++) {
		vertices.push_back(VertexFormat(glm::vec3(cos(step * i), sin(step * i), 0), outsideColor));
	}
	for (int i = 1; i < resolution; i++) {
		indices.push_back(0);
		indices.push_back(i);
		indices.push_back(i + 1);
	}
	indices.push_back(0);
	indices.push_back(resolution);
	indices.push_back(1);
	mesh->ClearData();
	mesh->InitFromData(vertices, indices);
}

TankDeath::TankDeath(float x, float y, float total_time, float scale, float max_scale, glm::vec3 insideColor, glm::vec3 outsideColor)
	: AnimationIncrease(x, y, total_time, scale, max_scale) {
	vector<VertexFormat> vertices;
	vertices.push_back(VertexFormat(glm::vec3(0, 0, 0), insideColor));
	vertices.push_back(VertexFormat(glm::vec3(8, 1, 0), outsideColor));
	vertices.push_back(VertexFormat(glm::vec3(2, 1, 0), outsideColor));
	vertices.push_back(VertexFormat(glm::vec3(0, 5, 0), outsideColor));
	vertices.push_back(VertexFormat(glm::vec3(-2, 1, 0), outsideColor));
	vertices.push_back(VertexFormat(glm::vec3(-6, 3, 0), outsideColor));
	vertices.push_back(VertexFormat(glm::vec3(-2, -1, 0), outsideColor));
	vertices.push_back(VertexFormat(glm::vec3(-6, -5, 0), outsideColor));
	vertices.push_back(VertexFormat(glm::vec3(-2, -3, 0), outsideColor));
	vertices.push_back(VertexFormat(glm::vec3(4, -5, 0), outsideColor));
	vertices.push_back(VertexFormat(glm::vec3(2, -1, 0), outsideColor));
	vector<unsigned int> indices;
	for (int i = 1; i < 10; i++) {
		indices.push_back(0);
		indices.push_back(i);
		indices.push_back(i + 1);
	}
	indices.push_back(0);
	indices.push_back(10);
	indices.push_back(1);
	mesh->ClearData();
	mesh->InitFromData(vertices, indices);
}
