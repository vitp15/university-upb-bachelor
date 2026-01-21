#include "lab_m1/teme/tema2/utils/headers/Gate.h"
#include "lab_m1/teme/tema2/utils/primitive.h"
#include "lab_m1/teme/tema2/utils/utils.h"
#include "lab_m1/teme/tema2/tema2.h"
#include "lab_m1/teme/tema2/utils/transform3D.h"

using namespace std;
using namespace glm;
using namespace transform3D;

namespace tema2 {
	Gate::Gate(vec3 color, float x, float y, float z, float scale, bool rotate90)
		: Obstacle(color, x, z, scale), y(y), rotate90(rotate90) {
		main = new Mesh("gate");
		initCube(main, color);
		currActive = false;
		passed = false;
		blocked = false;
		colorActive = vec3(0, 1, 0);
		colorPassed = vec3(0, 0, 0);
		colorBlocked = vec3(1, 0, 0);
	}

	Gate::~Gate() {
	}

	void Gate::drawObstacle(m1::Tema2* scene) {
		vec3 color = currActive ? colorActive : (passed ? colorPassed : (blocked ? colorBlocked : this->color));
		mat4 modelMatrix = mat4(1);
		modelMatrix *= Translate(x, y, z) * RotateOY(rotate90 ? M_PI / 2 : 0);
		scene->RenderMainMeshWithColor(main, color, modelMatrix * Scale(6 * scale, 0.3 * scale, 0.3 * scale));
		scene->RenderMainMeshWithColor(main, color, modelMatrix * Translate((- 3 + 0.15) * scale, 0, 0) * Scale(0.3 * scale, 6 * scale, 0.3 * scale));
		scene->RenderMainMeshWithColor(main, color, modelMatrix * Translate((3 - 0.15) * scale, 0, 0) * Scale(0.3 * scale, 6 * scale, 0.3 * scale));
		scene->RenderMainMeshWithColor(main, color, modelMatrix * Translate(0, (6 - 0.3) * scale, 0) * Scale(6 * scale, 0.3 * scale, 0.3 * scale));
	}

	vec3 Gate::getActiveColor() {
		return colorActive;
	}

	void Gate::drawMinMapObstacle(m1::Tema2* scene) {
		vec3 color = currActive ? colorActive : (passed ? colorPassed : (blocked ? colorBlocked : this->color));
		mat4 modelMatrix = mat4(1);
		modelMatrix *= Translate(x, y, z) * RotateOY(rotate90 ? M_PI / 2 : 0);
		scene->RenderMinMapMeshWithColor(main, color, modelMatrix * Scale(6 * scale, 0.3 * scale, 0.3 * scale));
	}

	float Gate::getConflictRadius(float maxScale) {
		return maxScale * 3;
	}

	vec3 Gate::collisionSphere(vec3 sphereCenter, float sphereRadius) {
		float xWidth, zWidth;
		if (rotate90) {
			xWidth = scale * 0.3;
			zWidth = scale * 6;
		}
		else {
			xWidth = scale * 6;
			zWidth = scale * 0.3;
		}
		vec3 boxMins1 = vec3(x - xWidth / 2, y, z - zWidth / 2);
		vec3 boxMaxs1 = vec3(x + xWidth / 2, y + scale * 0.3, z + zWidth / 2);
		vec3 boxMins2 = vec3(x - xWidth / 2, y + scale * (6 - 0.3), z - zWidth / 2);
		vec3 boxMaxs2 = vec3(x + xWidth / 2, y + scale * 6, z + zWidth / 2);
		vec3 boxMins3, boxMaxs3, boxMins4, boxMaxs4;
		if (!rotate90) {
			boxMins3 = vec3(x - scale * 6 / 2, y, z - scale * 0.3 / 2);
			boxMaxs3 = vec3(x - scale * (6 - 0.3) / 2, y + scale * 6, z + scale * 0.3 / 2);
			boxMins4 = vec3(x + scale * (6 - 0.3) / 2, y, z - scale * 0.3 / 2);
			boxMaxs4 = vec3(x + scale * 6 / 2, y + scale * 6, z + scale * 0.3 / 2);
		} else {
			boxMins3 = vec3(x - scale * 0.3 / 2, y, z - scale * 6 / 2);
			boxMaxs3 = vec3(x + scale * 0.3 / 2, y + scale * 6, z - scale * (6 - 0.3) / 2);
			boxMins4 = vec3(x - scale * 0.3 / 2, y, z + scale * (6 - 0.3) / 2);
			boxMaxs4 = vec3(x + scale * 0.3 / 2, y + scale * 6, z + scale * 6 / 2);
		}
		vec3 collision1 = collisionsphereBox(sphereRadius, sphereCenter, boxMins1, boxMaxs1);
		if (collision1 != vec3(-1)) {
			return collision1;
		}
		vec3 collision2 = collisionsphereBox(sphereRadius, sphereCenter, boxMins2, boxMaxs2);
		if (collision2 != vec3(-1)) {
			return collision2;
		}
		vec3 collision3 = collisionsphereBox(sphereRadius, sphereCenter, boxMins3, boxMaxs3);
		if (collision3 != vec3(-1)) {
			return collision3;
		}
		vec3 collision4 = collisionsphereBox(sphereRadius, sphereCenter, boxMins4, boxMaxs4);
		if (collision4 != vec3(-1)) {
			return collision4;
		}
		return vec3(-1);
	}

	bool Gate::checkIfPassed(vec3 sphereCenter) {
		if (currActive) {
			if (!rotate90) {
				float xWidth = scale * 6;
				vec3 boxMins = vec3(x - xWidth / 2, y, z);
				vec3 boxMaxs = vec3(x + xWidth / 2, y + scale * 6, z);
				return collisionsphereBox(0.1, sphereCenter, boxMins, boxMaxs) != vec3(-1);
			} else {
				float zWidth = scale * 6;
				vec3 boxMins = vec3(x, y, z - zWidth / 2);
				vec3 boxMaxs = vec3(x, y + scale * 6, z + zWidth / 2);
				return collisionsphereBox(0.1, sphereCenter, boxMins, boxMaxs) != vec3(-1);
			}
		}
		return false;
	}

	void Gate::setCollors(vec3 colorActive, vec3 colorPassed, vec3 colorBlocked) {
		this->colorActive = colorActive;
		this->colorPassed = colorPassed;
		this->colorBlocked = colorBlocked;
	}

	void Gate::setPassed() {
		passed = true;
		blocked = false;
		currActive = false;
	}

	void Gate::setBlocked() {
		blocked = true;
		currActive = false;
		passed = false;
	}

	void Gate::setActive() {
		currActive = true;
		passed = false;
		blocked = false;
	}
}
