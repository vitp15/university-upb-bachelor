#pragma once

#include "components/simple_scene.h"
#include "lab_m1/teme/tema2/utils/headers/Obstacle.h"

using namespace glm;
using namespace std;

namespace tema2 {
	bool conflicts(float x, float z, float radius1, float radius2, float x_cord, float z_cord);
	bool obstacleConflicts(vector<Obstacle*>& obstacles, float radius, float x, float z, float maxScale);
	vec3 collisionsphereBox(float sphereRadius, vec3 sphereCenter, vec3 boxMins, vec3 boxMaxs);
	vec3 collisionsphereCylinder(float sphereRadius, vec3 sphereCenter, vec3 cylinderCenter, float cylinderRadius, float cylinderHeight);
	vec3 collisionSphereCone(float sphereRadius, vec3 sphereCenter, vec3 coneTip, float coneHeight, float coneBaseRadius);
	float getXFrom1900(float x, float xResolutuion);
	float getYFrom980(float y, float yResolution);
}
