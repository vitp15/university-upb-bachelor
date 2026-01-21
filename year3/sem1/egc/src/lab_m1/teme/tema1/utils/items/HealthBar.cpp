#include "lab_m1/teme/tema1/utils/headers/HealthBar.h"
#include "components/simple_scene.h"
#include "lab_m1/teme/tema1/utils/transform2D.h"

using namespace std;

HealthBar::HealthBar(float health, float max_health, glm::vec3 color1, glm::vec3 color2, glm::vec3 backgound_color)
	: health(health), max_health(max_health), color1(color1), color2(color2), backgound_color(backgound_color) {
	mesh = new Mesh("health_bar");
}

HealthBar::~HealthBar() {
}

Mesh* HealthBar::getMesh() {
	float length = health / max_health * 14;
	vector<VertexFormat> vertices = {
		VertexFormat(glm::vec3(-7, 0, 0), color1),
		VertexFormat(glm::vec3(-7 + length, 0, 0), color2),
		VertexFormat(glm::vec3(-7 + length, 2, 0), color2),
		VertexFormat(glm::vec3(-7, 2, 0), color1),
		VertexFormat(glm::vec3(-7, 0, 0), backgound_color),
		VertexFormat(glm::vec3(7,0, 0), backgound_color),
		VertexFormat(glm::vec3(7, 2, 0), backgound_color),
		VertexFormat(glm::vec3(-7, 2, 0), backgound_color)
	};
	vector<unsigned int> indices = {
		0, 1, 2,
		0, 2, 3,
		4, 5, 6,
		4, 6, 7
	};
	mesh->ClearData();
	mesh->InitFromData(vertices, indices);
	return mesh;
}
