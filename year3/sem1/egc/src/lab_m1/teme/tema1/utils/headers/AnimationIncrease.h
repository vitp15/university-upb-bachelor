#pragma once
#include "components/simple_scene.h"

using namespace std;

class AnimationIncrease {
public:
	AnimationIncrease(float x, float y,	float total_time, float scale, float max_scale);
	~AnimationIncrease();

	Mesh* getMesh();
	glm::mat3 getAnimMatrix();
	void update(float delta_time);

private:
	float x, y;
	float time, total_time;
	float scale, max_scale;

protected:
	Mesh* mesh;
};

class ProjectileColision : public AnimationIncrease {
public:
	ProjectileColision(float x, float y, float total_time, float scale, float max_scale, glm::vec3 insideColor, glm::vec3 outsideColor);

private:
	int resolution;
};

class TankDeath : public AnimationIncrease {
public:
	TankDeath(float x, float y, float total_time, float scale, float max_scale, glm::vec3 insideColor, glm::vec3 outsideColor);
};
