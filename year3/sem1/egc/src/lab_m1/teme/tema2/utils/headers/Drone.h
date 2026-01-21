#pragma once

#include "components/simple_scene.h"
#include "lab_m1/teme/tema2/utils/camera.h"

using namespace glm;

namespace m1 {
	class Tema2;
}

namespace tema2 {
	class Drone {
	public:
		Drone(string selfDir, vec3 bodyColor, vec3 propellerColor, vec3 packetColor, float scale, float stopTime, float nextCollision);
		~Drone();
		void drawDrone(m1::Tema2* scene, Camera* camera, float deltaTimeSeconds);
		void drawMinMapDrone(m1::Tema2* scene, Camera* camera);
		void riseSpeed(float deltaTimeSeconds);
		float getSpeed();
		void setSpeed(float speed);
		float getColiderRadius();
		void collision();
		float getLastCollision();
		float getStopTime();
		bool getHasPacket();
		void setHasPacket(bool hasPacket);
		bool getSeePacket();
		void setSeePacket(bool seePacket);
		float getScale();

	private:
		Mesh *cube;
		vec3 bodyColor, propellerColor, packetColor;
		float scale;
		float angle;
		float speed;
		float lastCollision, stopTime, nextCollision;
		bool hasPacket, seePacket;
	};
}
