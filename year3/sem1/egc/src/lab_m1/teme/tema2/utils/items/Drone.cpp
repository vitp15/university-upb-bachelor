#include "lab_m1/teme/tema2/utils/headers/Drone.h"
#include "lab_m1/teme/tema2/tema2.h"
#include "lab_m1/teme/tema2/utils/transform3D.h"

using namespace std;
using namespace glm;
using namespace transform3D;

namespace tema2 {
	Drone::Drone(string selfDir, vec3 bodyColor, vec3 propellerColor, vec3 packetColor, float scale, float stopTime, float nextCollision)
		: bodyColor(bodyColor), propellerColor(propellerColor), packetColor(packetColor), scale(scale), stopTime(stopTime), nextCollision(nextCollision) {
		cube = new Mesh("body");
		cube->LoadMesh(PATH_JOIN(selfDir, RESOURCE_PATH::MODELS, "primitives"), "box.obj");
		angle = 0;
		speed = 0;
		lastCollision = -1;
		hasPacket = false;
		seePacket = true;
	}

	Drone::~Drone() {
	}

	void Drone::drawDrone(m1::Tema2* scene, Camera* camera, float deltaTimeSeconds) {
		if (lastCollision >= 0 && lastCollision <= nextCollision) {
			lastCollision += deltaTimeSeconds;
		} else if (lastCollision > nextCollision) {
			lastCollision = -1;
		}
		if (speed < 0) {
			speed += deltaTimeSeconds * 10;
			if (speed > 0) {
				speed = 0;
			}
		}
		mat4 cameraMatrix = Translate(camera->position.x - glm::normalize(camera->up).x * 1.4 * scale, 
			camera->position.y - glm::normalize(camera->up).y * 1.4 * scale,
			camera->position.z - glm::normalize(camera->up).z * 1.4 * scale) * camera->GetRotationMatrix();

		angle += deltaTimeSeconds / 0.6 * 2 * M_PI;
		if (angle > 2 * M_PI) {
			angle -= 2 * M_PI;
		}

		mat4 modelMatrix = cameraMatrix * Scale(scale, scale, scale) * RotateOY(M_PI / 4);
		scene->RenderMainMeshWithColor(cube, bodyColor, modelMatrix * Scale(9, 1, 0.8)); // body cilinder 1
		scene->RenderMainMeshWithColor(cube, bodyColor + vec3(0.05, 0.05, 0.05), modelMatrix * Translate(4, 0.9, 0) * Scale(1, 0.8, 0.8)); // body cub 1
		scene->RenderMainMeshWithColor(cube, bodyColor + vec3(0.05, 0.05, 0.05), modelMatrix * Translate(-4, 0.9, 0) * Scale(1, 0.8, 0.8)); // body cub 2

		mat4 modelMatrix1 = RotateOY(angle) * Scale(3, (float) 1 / 12, (float) 1 / 2);
		scene->RenderMainMeshWithColor(cube, propellerColor, modelMatrix * Translate(4, (float) 322 / 240, 0) * modelMatrix1); // propeller 1
		scene->RenderMainMeshWithColor(cube, propellerColor, modelMatrix * Translate(-4, (float) 322 / 240, 0) * modelMatrix1); // propeller 2

		modelMatrix = cameraMatrix * Scale(scale, scale, scale) * RotateOY(-M_PI / 4);
		scene->RenderMainMeshWithColor(cube, bodyColor, modelMatrix * Scale(9, 1, 0.8)); // body cilinder 2
		scene->RenderMainMeshWithColor(cube, bodyColor + vec3(0.05, 0.05, 0.05), modelMatrix * Translate(4, 0.9, 0) * Scale(1, 0.8, 0.8)); // body cub 3
		scene->RenderMainMeshWithColor(cube, bodyColor + vec3(0.05, 0.05, 0.05), modelMatrix * Translate(-4, 0.9, 0) * Scale(1, 0.8, 0.8)); // body cub 4

		modelMatrix1 = RotateOY(angle + M_PI / 2) * Scale(3, (float) 1 / 12, (float) 1 / 2);
		scene->RenderMainMeshWithColor(cube, propellerColor, modelMatrix * Translate(4, (float) 322 / 240, 0) * modelMatrix1); // propeller 3
		scene->RenderMainMeshWithColor(cube, propellerColor, modelMatrix * Translate(-4, (float) 322 / 240, 0) * modelMatrix1); // propeller 4

		if (hasPacket && seePacket) {
			scene->RenderMainMeshWithColor(cube, packetColor, modelMatrix * Translate(0, 2, 0) * Scale(3, 3, 3)); // packet
		}
	}

	void Drone::drawMinMapDrone(m1::Tema2* scene, Camera* camera) {
		float angle = atan2(camera->forward.x, camera->forward.z) + M_PI;
		mat4 cameraMatrix = Translate(camera->position.x - glm::normalize(camera->up).x * 1.4 * scale,
			camera->position.y - glm::normalize(camera->up).y * 1.4 * scale,
			camera->position.z - glm::normalize(camera->up).z * 1.4 * scale) * RotateOY(angle);
		mat4 modelMatrix = cameraMatrix * Scale(scale, scale, scale) * RotateOY(M_PI / 4);
		scene->RenderMinMapMeshWithColor(cube, bodyColor, modelMatrix * Scale(9, 2, 2)); // body cilinder 1
		modelMatrix = cameraMatrix * Scale(scale, scale, scale) * RotateOY(-M_PI / 4);
		scene->RenderMinMapMeshWithColor(cube, bodyColor, modelMatrix * Scale(9, 2, 2)); // body cilinder 2

		if (hasPacket) {
			scene->RenderMinMapMeshWithColor(cube, packetColor, modelMatrix * Translate(0, 2, 0) * Scale(3, 3, 3)); // packet
		}
	}

	void Drone::riseSpeed(float deltaTimeSeconds) {
		speed += deltaTimeSeconds * 10;
		if (speed > 30) {
			speed = 30;
		}
		if (speed < 0) {
			speed = 0;
		}
	}

	float Drone::getSpeed() {
		return speed;
	}

	void Drone::setSpeed(float speed) {
		this->speed = speed;
	}

	float Drone::getColiderRadius() {
		return 3 * scale;
	}

	void Drone::collision() {
		if (lastCollision == -1) {
			lastCollision = 0;
		}
	}

	float Drone::getLastCollision() {
		return lastCollision;
	}

	float Drone::getStopTime() {
		return stopTime;
	}

	bool Drone::getHasPacket() {
		return hasPacket;
	}

	void Drone::setHasPacket(bool hasPacket) {
		this->hasPacket = hasPacket;
	}

	bool Drone::getSeePacket() {
		return seePacket;
	}

	void Drone::setSeePacket(bool seePacket) {
		this->seePacket = seePacket;
	}

	float Drone::getScale() {
		return scale;
	}
}
