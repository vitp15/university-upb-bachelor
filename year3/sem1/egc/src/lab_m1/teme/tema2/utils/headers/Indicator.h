#pragma once

#include "components/simple_scene.h"
#include "lab_m1/teme/tema2/utils/headers/Obstacle.h"

using namespace glm;

namespace m1 {
	class Tema2;
}

namespace tema2 {
	class Indicator {
	public:
		Indicator(vec3 color, float x, float z, vec3 destinationPos);
		~Indicator();
		void draw(m1::Tema2* scene, vec3 sourcePos, vec3 droneForward);
		void setColor(vec3 color);
		void setDestinationPos(vec3 destinationPos);

	private:
		float x, z;
		vec3 color;
		Mesh* main;
		vec3 destinationPos;
	};
}
