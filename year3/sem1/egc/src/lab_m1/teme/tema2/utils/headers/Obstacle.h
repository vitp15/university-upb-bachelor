#pragma once

#include "components/simple_scene.h"
#include "lab_m1/teme/tema2/utils/camera.h"

using namespace glm;

namespace m1 {
	class Tema2;
}

namespace tema2 {
	class Obstacle {
	public:
		Obstacle(vec3 color, float x, float z, float scale);
		~Obstacle();
		float getX();
		float getZ();
		virtual void drawObstacle(m1::Tema2* scene);
		virtual void drawMinMapObstacle(m1::Tema2* scene);
		virtual float getConflictRadius(float maxScale);
		virtual vec3 collisionSphere(vec3 sphereCenter, float sphereRadius);

	protected:
		Mesh* main;
		vec3 color;
		float x, z, scale;
	};

	class Building : public Obstacle {
	public:
		Building(vec3 color, float x, float z, float scale, float rotation);
		~Building();
		void drawObstacle(m1::Tema2* scene) override;
		void drawMinMapObstacle(m1::Tema2* scene) override;
		float getConflictRadius(float maxScale) override;
		vec3 collisionSphere(vec3 sphereCenter, float sphereRadius) override;

	private:
		float rotation;
	};

	class Tree : public Obstacle {
	public:
		Tree(vec3 color, vec3 trunkColor, float x, float z, float scale, bool moreLeaves);
		~Tree();
		void drawObstacle(m1::Tema2* scene) override;
		void drawMinMapObstacle(m1::Tema2* scene) override;
		float getConflictRadius(float maxScale) override;
		vec3 collisionSphere(vec3 sphereCenter, float sphereRadius) override;

	private:
		Mesh* trunk;
		vec3 trunkColor;
		bool moreLeaves;
	};
}
