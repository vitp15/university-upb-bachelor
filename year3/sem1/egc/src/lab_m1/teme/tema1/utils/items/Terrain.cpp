#include "lab_m1/teme/tema1/utils/headers/Terrain.h"
#include "core/engine.h"
#include "utils/gl_utils.h"

using namespace std;

Terrain::Terrain(vector<float>& a, vector<float>& theta, int resolution, float scale, float y_min, float y_max)
	: a(a), theta(theta), resolution(resolution), scale(scale), y_min(y_min), y_max(y_max) {
	mesh = new Mesh("terrain");
	color = glm::vec3(1, 1, 1);
	generateYPos();
}

void Terrain::generateYPos() {
	y_pos.clear();
	y_pos.reserve(resolution + 1);
	float step = scale / resolution;
	for (int i = 0; i <= resolution; i++) {
		float x = i * step;
		float y = 0;
		for (int j = 0; j < COMPLEXITY; j++) {
			y += a[j] * sin(theta[j] * x);
		}
		y_pos.push_back(y);
	}
}

void Terrain::setView(float view_x_min, float view_x_max, float view_y_min, float view_y_max) {
	this->view_x_min = view_x_min;
	this->view_x_max = view_x_max;
	this->view_y_min = view_y_min;
	this->view_y_max = view_y_max;
}

void Terrain::updateColor(glm::vec3 color) {
	this->color = color;
}

void Terrain::updateMesh() {
	vector<VertexFormat> vertices;
	vector<unsigned int> indices;
	float step = scale / resolution;
	for (int i = 0; i <= resolution; i++) {
		float x = i * step / scale * (view_x_max - view_x_min);
		float y = (y_pos[i] - y_min) / (y_max - y_min) * (view_y_max - view_y_min);
		vertices.push_back(VertexFormat(glm::vec3(x, y, 0), color));
		vertices.push_back(VertexFormat(glm::vec3(x, 0, 0), color));
	}
	for (int i = 0; i < resolution; i++) {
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

bool Terrain::checkCollision(float x, float y, float damage_radius, float tank_scale, float bullet_radius) {
	float projection_x, projection_y;
	getRealCoordinates((x - view_x_min) / (view_x_max - view_x_min) * scale, projection_x, projection_y);
	if (projection_y > y || abs(projection_y - y) <= bullet_radius * tank_scale) {
		float x_relative = (projection_x - view_x_min) / (view_x_max - view_x_min) * scale;
		float y_relative = (projection_y - view_y_min) / (view_y_max - view_y_min) * (y_max - y_min) + y_min;
		float from = min(max(0.0f, x_relative - damage_radius), scale);
		float to = max(0.0f, min(scale, x_relative + damage_radius));
		float step = scale / resolution;
		int total_steps = (to - from) / step;
		for (int i = from / step; i <= to / step; i++) {
			float x = i * step;
			if ((x - x_relative) * (x - x_relative) <= damage_radius * damage_radius) {
				float y_max = -1 * sqrt(damage_radius * damage_radius - (x - x_relative) * (x - x_relative)) + y_relative - damage_radius; // (-damage_radius to be more in depth)
				if (y_pos[i] > y_max) {
					y_pos[i] = max(y_max, y_min);
				}
			}
		}
		updateMesh();
		return true;
	} else {
		return false;
	}
}

void Terrain::checkSlip(float deltaTime, float epsilon, float distance) {
	float step = scale / resolution;
	bool changed = false;
	float relative_delta_time = (deltaTime * 60) / (view_y_max - view_y_min) * (y_max - y_min);
	float relative_epsilon = epsilon / (view_y_max - view_y_min) * (y_max - y_min);
	for (int i = 0; i < resolution; i++) {
		float y_real = (y_pos[i] - y_min) / (y_max - y_min) * (view_y_max - view_y_min);
		float y_next_real = (y_pos[i + 1] - y_min) / (y_max - y_min) * (view_y_max - view_y_min);
		if (y_real - y_next_real >= distance) {
			y_pos[i] -= min(relative_delta_time, epsilon);
			changed = true;
		} else if (y_next_real - y_real >= distance) {
			y_pos[i + 1] -= min(relative_delta_time, epsilon);
			changed = true;
		}
	}
	if (changed) {
		updateMesh();
	}
}

Mesh* Terrain::getMesh() {
	return mesh;
}

float Terrain::getScale() {
	return scale;
}

int Terrain::getResolution() {
	return resolution;
}

vector<float>* Terrain::getYPos() {
	return &y_pos;
}

void Terrain::getView(float& view_x_min, float& view_x_max, float& view_y_min, float& view_y_max) {
	view_x_min = this->view_x_min;
	view_x_max = this->view_x_max;
	view_y_min = this->view_y_min;
	view_y_max = this->view_y_max;
}

void Terrain::getYScale(float& y_min, float& y_max) {
	y_min = this->y_min;
	y_max = this->y_max;
}

void Terrain::getRealCoordinates(float relative_x, float& x, float& y) {
	float step = scale / resolution;
	int a_x = relative_x / step;
	int b_x = a_x + 1;
	if (b_x > resolution) {
		b_x = resolution;
		a_x = b_x - 1;
	}
	if (a_x < 0) {
		a_x = 0;
		b_x = 1;
	}
	float a_y = y_pos[a_x];
	float b_y = y_pos[b_x];
	float t = (relative_x - a_x * step) / (b_x * step - a_x * step);
	float relative_y = a_y + t * (b_y - a_y);

	x = relative_x / scale * (view_x_max - view_x_min);
	y = (relative_y - y_min) / (y_max - y_min) * (view_y_max - view_y_min);
}
