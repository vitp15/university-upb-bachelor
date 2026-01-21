#pragma once

#include "components/simple_scene.h"
#include "lab_m1/teme/tema1/utils/headers/Terrain.h"

class HealthBar;

class HealthBar {
public:
	HealthBar(float health, float max_health, glm::vec3 color1, glm::vec3 color2, glm::vec3 backgound_color);
	~HealthBar();
	Mesh* getMesh();

private:
	float health;
	float max_health;
	glm::vec3 color1;
	glm::vec3 color2;
	glm::vec3 backgound_color;
	Mesh* mesh;
};
