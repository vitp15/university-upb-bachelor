#include "lab_m1/teme/tema2/utils/utils.h"

float max(float a, float b) {
	return a > b ? a : b;
}

float min(float a, float b) {
	return a < b ? a : b;
}

namespace tema2 {
	bool conflicts(float x, float z, float radius1, float radius2, float x_cord, float z_cord) {
		return (x - x_cord) * (x - x_cord) + (z - z_cord) * (z - z_cord) <= (radius1 + radius2) * (radius1 + radius2);
	}

	bool obstacleConflicts(vector<Obstacle*> &obstacles, float radius, float x, float z, float maxScale) {
		for (auto obstacle : obstacles) {
			if (conflicts(x, z, radius, obstacle->getConflictRadius(maxScale), obstacle->getX(), obstacle->getZ())) {
				return true;
			}
		}
		return false;
	}

	vec3 collisionsphereBox(float sphereRadius, vec3 sphereCenter, vec3 boxMins, vec3 boxMaxs) {
		float x = max(boxMins.x, min(sphereCenter.x, boxMaxs.x));
		float y = max(boxMins.y, min(sphereCenter.y, boxMaxs.y));
		float z = max(boxMins.z, min(sphereCenter.z, boxMaxs.z));

		if (vec3(x, y, z) == sphereCenter) {
			// because normalize will return nan (division by 0)
			return vec3(-1);
		}

		float distance = sqrt((x - sphereCenter.x) * (x - sphereCenter.x) +
			(y - sphereCenter.y) * (y - sphereCenter.y) +
			(z - sphereCenter.z) * (z - sphereCenter.z));

		if (distance < sphereRadius) {
			return vec3(x, y, z) + glm::normalize(sphereCenter - vec3(x, y, z)) * sphereRadius;
		} else {
			return vec3(-1);
		}
	}

	vec3 collisionsphereCylinder(float sphereRadius, vec3 sphereCenter, vec3 cylinderCenter, float cylinderRadius, float cylinderHeight) {
		float x = max(cylinderCenter.x - cylinderRadius, min(sphereCenter.x, cylinderCenter.x + cylinderRadius));
		float y = max(cylinderCenter.y, min(sphereCenter.y, cylinderCenter.y + cylinderHeight));
		float z = max(cylinderCenter.z - cylinderRadius, min(sphereCenter.z, cylinderCenter.z + cylinderRadius));

		if (vec3(x, y, z) == sphereCenter) {
			// because normalize will return nan (division by 0)
			return vec3(-1);
		}

		float distance = sqrt((x - sphereCenter.x) * (x - sphereCenter.x) +
			(y - sphereCenter.y) * (y - sphereCenter.y) +
			(z - sphereCenter.z) * (z - sphereCenter.z));

		if (distance < sphereRadius + cylinderRadius) {
			return vec3(x, y, z) + glm::normalize(sphereCenter - vec3(x, y, z)) * (sphereRadius + cylinderRadius);
		} else {
			return vec3(-1);
		}
	}

	vec3 collisionSphereCone(float sphereRadius, vec3 sphereCenter, vec3 coneTip, float coneHeight, float coneBaseRadius) {
		vec3 relativeCenter = { sphereCenter.x - coneTip.x, sphereCenter.y - coneTip.y + coneHeight, sphereCenter.z - coneTip.z };

		if (relativeCenter.y + sphereRadius < 0 || relativeCenter.y - sphereRadius > coneHeight) {
			return vec3(-1);
		}

		float curentRadius = coneBaseRadius - coneBaseRadius * (relativeCenter.y / coneHeight);
		float distanceOY = glm::distance(relativeCenter, glm::vec3(0, relativeCenter.y, 0));

		if (distanceOY < curentRadius + sphereRadius) {
			if (sphereCenter.y < coneTip.y - coneHeight) { // sphere is under cone
				vec3 contactPoint = sphereCenter;
				contactPoint.y = coneTip.y - coneHeight - sphereRadius;
				return contactPoint;
			} else if (relativeCenter != vec3(0)) {
				vec3 contactPoint = glm::normalize(vec3(relativeCenter.x, 0, relativeCenter.z)) * (curentRadius + sphereRadius);
				contactPoint.y = relativeCenter.y;
				return vec3(contactPoint.x + coneTip.x, contactPoint.y + coneTip.y - coneHeight, contactPoint.z + coneTip.z);
			}
		}
		return vec3(-1);
	}

	float getXFrom1900(float x, float xResolutuion) {
		return x / 1900 * xResolutuion;
	}

	float getYFrom980(float y, float yResolution) {
		return y / 980 * yResolution;
	}
}
