#pragma once

#include "components/simple_scene.h"

using namespace glm;

namespace m1 {
	class Tema2;
}

namespace tema2 {
	class Projectile {
	public:
		Projectile(string selfDir, vec3 color, float x, float y, float z, float scale, float speed, vec3 direction, float maxTime);
		~Projectile();
		void drawProjectile(m1::Tema2* scene);
		void updateProjectile(float deltaTimeSeconds);
		float getColiderRadius();
		vec3 getPosition();
		bool isActive();

	private:
		Mesh* main;
		vec3 color;
		float x, y, z, scale;
		vec3 direction;
		float maxTime;
		float currTime;
		float speed;
	};
}
