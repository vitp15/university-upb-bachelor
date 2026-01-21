#include "lab_m1/teme/tema2/utils/headers/Projectile.h"
#include "lab_m1/teme/tema2/tema2.h"
#include "lab_m1/teme/tema2/utils/transform3D.h"

using namespace transform3D;

namespace tema2 {
	Projectile::Projectile(string selfDir, vec3 color, float x, float y, float z, float scale, float speed, vec3 direction, float maxTime)
		: color(color), x(x), y(y), z(z), scale(scale), speed(speed), direction(direction), maxTime(maxTime), currTime(0) {
		main = new Mesh("projectile");
		main->LoadMesh(PATH_JOIN(selfDir, RESOURCE_PATH::MODELS, "primitives"), "sphere.obj");
	}

	Projectile::~Projectile() {
	}

	void Projectile::drawProjectile(m1::Tema2* scene) {
		if (currTime > maxTime) {
			return;
		}
		mat4 modelMatrix = Translate(x, y, z) * Scale(0.7 * scale, 0.7 * scale, 0.7 * scale);
		scene->RenderMainMeshWithColor(main, color, modelMatrix);
	}

	void Projectile::updateProjectile(float deltaTimeSeconds) {
		x += direction.x * deltaTimeSeconds * speed;
		y += direction.y * deltaTimeSeconds * speed;
		z += direction.z * deltaTimeSeconds * speed;
		currTime += deltaTimeSeconds;
	}

	float Projectile::getColiderRadius() {
		return 1 * scale; // to can be detect if move faster (real was 0.7 but exist risc to dont detect collision)
	}

	vec3 Projectile::getPosition() {
		return vec3(x, y, z);
	}

	bool Projectile::isActive() {
		return currTime <= maxTime;
	}
}
