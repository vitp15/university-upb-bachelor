#include "lab_m1/teme/tema2/utils/headers/Obstacle.h"
#include "lab_m1/teme/tema2/utils/primitive.h"
#include "lab_m1/teme/tema2/utils/utils.h"
#include "lab_m1/teme/tema2/tema2.h"
#include "lab_m1/teme/tema2/utils/transform3D.h"

using namespace std;
using namespace glm;
using namespace transform3D;

namespace tema2 {
	Obstacle::Obstacle(vec3 color, float x, float z, float scale)
		: color(color), x(x), z(z), scale(scale) {
		main = new Mesh("body");
	}

	Obstacle::~Obstacle() {
	}

	float Obstacle::getX() {
		return x;
	}

	float Obstacle::getZ() {
		return z;
	}

	float Obstacle::getConflictRadius(float maxScale) {
		return maxScale * 5;
	}

	void Obstacle::drawObstacle(m1::Tema2* scene) {
	}

	void Obstacle::drawMinMapObstacle(m1::Tema2* scene) {
	}

	vec3 Obstacle::collisionSphere(vec3 sphereCenter, float sphereRadius) {
		return vec3(-1);
	}

	Building::Building(vec3 color, float x, float z, float scale, float rotation)
		: Obstacle(color, x, z, scale), rotation(rotation) {
		main = new Mesh("building");
		initCube(main, color);
	}

	Building::~Building() {
	}

	void Building::drawObstacle(m1::Tema2* scene) {
		mat4 modelMatrix = mat4(1);
		modelMatrix *= Translate(x, 0, z);
		modelMatrix *= RotateOY(rotation);
		modelMatrix *= Scale(scale * 10, scale * 7, scale * 5);
		scene->RenderMainMeshWithColor(main, color, modelMatrix);
	}

	void Building::drawMinMapObstacle(m1::Tema2* scene) {
		mat4 modelMatrix = mat4(1);
		modelMatrix *= Translate(x, 0, z);
		modelMatrix *= RotateOY(rotation);
		modelMatrix *= Scale(scale * 10, scale * 7, scale * 5);
		scene->RenderMinMapMeshWithColor(main, color, modelMatrix);
	}

	float Building::getConflictRadius(float maxScale) {
		return maxScale * 7;
	}

	vec3 Building::collisionSphere(vec3 sphereCenter, float sphereRadius) {
		float xWidth, zWidth;
		if (rotation == 0) {
			xWidth = scale * 10;
			zWidth = scale * 5;
		} else {
			xWidth = scale * 5;
			zWidth = scale * 10;
		}
		vec3 boxMins = vec3(x - xWidth / 2, 0, z - zWidth / 2);
		vec3 boxMaxs = vec3(x + xWidth / 2, scale * 7, z + zWidth / 2);
		return collisionsphereBox(sphereRadius, sphereCenter, boxMins, boxMaxs);
	}

	Tree::Tree(vec3 color, vec3 trunkColor, float x, float z, float scale, bool moreLeaves)
		: Obstacle(color, x, z, scale), trunkColor(trunkColor), moreLeaves(moreLeaves) {
		main = new Mesh("leaves");
		initCone(main, color);
		trunk = new Mesh("trunk");
		initCylinder(trunk, trunkColor);
	}

	Tree::~Tree() {
	}

	void Tree::drawObstacle(m1::Tema2* scene) {
		mat4 modelMatrix = mat4(1);
		modelMatrix *= Translate(x, 0, z);
		scene->RenderMainMeshWithColor(trunk, trunkColor, modelMatrix * Scale(scale * 0.7, scale * 5.5, scale * 0.7));
		scene->RenderMainMeshWithColor(main, color, modelMatrix * Translate(0, scale * 5.5, 0) * Scale(scale * 5, scale * 4, scale * 5));
		scene->RenderMainMeshWithColor(main, color, modelMatrix * Translate(0, scale * 7.5, 0) * Scale(scale * 4, scale * 3, scale * 4));
		if (moreLeaves) {
			scene->RenderMainMeshWithColor(main, color, modelMatrix * Translate(0, scale * 9.3, 0) * Scale(scale * 2.8, scale * 1.8, scale * 2.8));
		}
	}

	void Tree::drawMinMapObstacle(m1::Tema2* scene) {
		mat4 modelMatrix = mat4(1);
		modelMatrix *= Translate(x, 0, z);
		scene->RenderMinMapMeshWithColor(main, color, modelMatrix * Translate(0, scale * 5.5, 0) * Scale(scale * 5, scale * 4, scale * 5));
	}

	float Tree::getConflictRadius(float maxScale) {
		return maxScale * 4;
	}

	vec3 Tree::collisionSphere(vec3 sphereCenter, float sphereRadius) {
		vec3 cone1Peak = vec3(x, scale * 9.5, z);
		vec3 cone2Peak = vec3(x, scale * 10.5, z);
		vec3 cone3Peak = vec3(x, scale * 11.1, z);
		vec3 cylinderCenter = vec3(x, 0, z);
		vec3 afterCylinder = collisionsphereCylinder(sphereRadius, sphereCenter, cylinderCenter, scale * 0.35, scale * 5.5);
		if (afterCylinder != vec3(-1)) {
			return afterCylinder;
		}
		if (moreLeaves) {
			vec3 afterCone3 = collisionSphereCone(sphereRadius, sphereCenter, cone3Peak, scale * 1.8, scale * 1.4);
			if (afterCone3 != vec3(-1)) {
				return afterCone3;
			}
		}
		vec3 afterCone2 = collisionSphereCone(sphereRadius, sphereCenter, cone2Peak, scale * 3, scale * 2);
		if (afterCone2 != vec3(-1)) {
			return afterCone2;
		}
		vec3 afterCone1 = collisionSphereCone(sphereRadius, sphereCenter, cone1Peak, scale * 4, scale * 2.5);
		if (afterCone1 != vec3(-1)) {
			return afterCone1;
		}
		return vec3(-1);
	}
}
