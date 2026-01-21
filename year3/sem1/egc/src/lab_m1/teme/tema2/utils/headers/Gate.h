#pragma once

#include "components/simple_scene.h"
#include "lab_m1/teme/tema2/utils/headers/Obstacle.h"

using namespace glm;

namespace m1 {
	class Tema2;
}

namespace tema2 {
	class Gate : public Obstacle {
	public:
		Gate(vec3 color, float x, float y, float z, float scale, bool rotate90);
		~Gate();
		void drawObstacle(m1::Tema2* scene) override;
		void drawMinMapObstacle(m1::Tema2* scene) override;
		float getConflictRadius(float maxScale) override;
		vec3 collisionSphere(vec3 sphereCenter, float sphereRadius) override;
		bool checkIfPassed(vec3 sphereCenter);
		void setCollors(vec3 colorActive, vec3 colorPassed, vec3 colorBlocked);
		void setPassed();
		void setBlocked();
		void setActive();
		vec3 getActiveColor();

	private:
		float y;
		bool rotate90, currActive, passed, blocked;
		vec3 colorActive, colorPassed, colorBlocked;
	};
}
