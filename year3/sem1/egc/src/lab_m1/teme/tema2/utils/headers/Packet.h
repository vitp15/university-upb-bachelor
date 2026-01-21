#pragma once

#include "components/simple_scene.h"
#include "lab_m1/teme/tema2/utils/headers/Obstacle.h"

using namespace glm;

namespace m1 {
	class Tema2;
}

namespace tema2 {
	class Packet : public Obstacle {
	public:
		Packet(vec3 color, float x, float y, float z);
		Packet(vec3 color, float x, float y, float z, float scale);
		~Packet();
		void drawObstacle(m1::Tema2* scene) override;
		void drawMinMapObstacle(m1::Tema2* scene) override;
		float getConflictRadius(float maxScale) override;
		vec3 collisionSphere(vec3 sphereCenter, float sphereRadius) override;
		void setXZ(float x, float z);
		bool getExist();
		void setExist(bool exist);
		vec3 getColor();

	private:
		bool exist;
		float y;
	};

	class PacketReciver : public Obstacle {
	public:
		PacketReciver(vec3 color, float x, float z, vec3 indicatorColor, vec3 packetColor, float maxAnimation);
		~PacketReciver();
		void drawObstacle(m1::Tema2* scene) override;
		void drawMinMapObstacle(m1::Tema2* scene) override;
		float getConflictRadius(float maxScale) override;
		vec3 collisionSphere(vec3 sphereCenter, float sphereRadius) override;
		void recivePacket();
		void update(float deltaTimeSeconds);
		float getX();
		float getZ();
		bool checkRecived(vec3 sphereCenter, float sphereRadius);
		vec3 getColor();

	private:
		float animationStart, maxAnimation;
		Mesh* packet;
		Mesh* indicator;
		vec3 indicatorColor, packetColor;
	};
}
