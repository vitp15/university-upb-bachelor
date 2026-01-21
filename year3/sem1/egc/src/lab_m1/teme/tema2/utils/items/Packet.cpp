#include "lab_m1/teme/tema2/utils/headers/Packet.h"
#include "lab_m1/teme/tema2/utils/primitive.h"
#include "lab_m1/teme/tema2/utils/utils.h"
#include "lab_m1/teme/tema2/tema2.h"
#include "lab_m1/teme/tema2/utils/transform3D.h"

using namespace std;
using namespace glm;
using namespace transform3D;

namespace tema2 {
	Packet::Packet(vec3 color, float x, float y, float z, float scale) 
		: Obstacle(color, x, z, scale), y(y) {
		main = new Mesh("packet");
		initCube(main, color);
		exist = false;
	}

	Packet::Packet(vec3 color, float x, float y, float z)
		: Obstacle(color, x, z, 1), y(y) {
		main = new Mesh("packet");
		initCube(main, color);
		exist = false;
	}

	Packet::~Packet() {
	}

	vec3 Packet::getColor() {
		return color;
	}

	void Packet::drawObstacle(m1::Tema2* scene) {
		if (!exist) {
			return;
		}
		mat4 modelMatrix = Translate(x, y, z) * Scale(scale, scale, scale);
		scene->RenderMainMeshWithColor(main, color, modelMatrix);
	}

	void Packet::drawMinMapObstacle(m1::Tema2* scene) {
		if (!exist) {
			return;
		}
		mat4 modelMatrix = Translate(x, y, z) * Scale(scale, scale, scale);
		scene->RenderMinMapMeshWithColor(main, color, modelMatrix);
	}

	float Packet::getConflictRadius(float maxScale) {
		return 1 * maxScale;
	}

	vec3 Packet::collisionSphere(vec3 sphereCenter, float sphereRadius) {
		if (!exist) {
			return vec3(-1);
		}
		vec3 boxMins = vec3(x - 1 * scale / 2, y, z - 1 * scale / 2);
		vec3 boxMaxs = vec3(x + 1 * scale / 2, y + 1 * scale, z + 1 * scale / 2);
		return collisionsphereBox(sphereRadius, sphereCenter, boxMins, boxMaxs);
	}

	void Packet::setXZ(float x, float z) {
		this->x = x;
		this->z = z;
	}

	bool Packet::getExist() {
		return this->exist;
	}

	void Packet::setExist(bool exist) {
		this->exist = exist;
	}

	PacketReciver::PacketReciver(vec3 color, float x, float z, vec3 indicatorColor, vec3 packetColor, float maxAnimation)
		: Obstacle(color, x, z, 1), indicatorColor(indicatorColor), packetColor(packetColor), maxAnimation(maxAnimation) {
		main = new Mesh("packetReciver");
		packet = new Mesh("packet");
		indicator = new Mesh("indicator");
		initCube(main, color);
		initCube(packet, packetColor);
		initCube(indicator, indicatorColor);
		animationStart = -1;
	}

	PacketReciver::~PacketReciver() {
	}

	vec3 PacketReciver::getColor() {
		return color;
	}

	void PacketReciver::update(float deltaTimeSeconds) {
		if (animationStart != -1) {
			animationStart += deltaTimeSeconds;
			if (animationStart > maxAnimation) {
				animationStart = -1;
			}
		}
	}

	void PacketReciver::drawObstacle(m1::Tema2* scene) {
		mat4 modelMatrix = Translate(x, 0, z);
		scene->RenderMainMeshWithColor(main, color, modelMatrix * Scale(2 * scale, 1.2 * scale, 2 * scale));
		scene->RenderMainMeshWithColor(indicator, indicatorColor, modelMatrix * Scale(0.1 * scale, 30 * scale, 0.1 * scale));
		if (animationStart != -1) {
			float y = 1.2 * scale - (1.2 * scale) * (animationStart / maxAnimation);
			scene->RenderMainMeshWithColor(packet, packetColor, Translate(0, y, 0) * modelMatrix * Scale(1 * scale, 1 * scale, 1 * scale));
		}
	}

	void PacketReciver::drawMinMapObstacle(m1::Tema2* scene) {
		mat4 modelMatrix = Translate(x, 0, z);
		scene->RenderMinMapMeshWithColor(main, color, modelMatrix * Scale(2 * scale, 1.2 * scale, 2 * scale));
		scene->RenderMinMapMeshWithColor(indicator, indicatorColor, modelMatrix * Scale(0.5 * scale, 30 * scale, 0.5 * scale));
		if (animationStart != -1) {
			float y = 1.2 * scale - (1.2 * scale) * (animationStart / maxAnimation);
			scene->RenderMinMapMeshWithColor(packet, packetColor, Translate(0, y, 0) * modelMatrix * Scale(1 * scale, 1 * scale, 1 * scale));
		}
	}

	float PacketReciver::getConflictRadius(float maxScale) {
		return 2 * maxScale;
	}

	vec3 PacketReciver::collisionSphere(vec3 sphereCenter, float sphereRadius) {
		vec3 boxMins = vec3(x - 2 * scale / 2, 0, z - 2 * scale / 2);
		vec3 boxMaxs = vec3(x + 2 * scale / 2, 1.2 * scale, z + 2 * scale / 2);
		return collisionsphereBox(sphereRadius, sphereCenter, boxMins, boxMaxs);
	}

	bool PacketReciver::checkRecived(vec3 sphereCenter, float sphereRadius) {
		vec3 boxMins = vec3(x - 0.1 * scale / 2, 0, z - 0.1 * scale / 2);
		vec3 boxMaxs = vec3(x + 0.1 * scale / 2, 30 * scale, z + 0.1 * scale / 2);
		return collisionSphere(sphereCenter, sphereRadius) != vec3(-1) 
			|| collisionsphereBox(sphereRadius, sphereCenter, boxMins, boxMaxs) != vec3(-1);
	}

	void PacketReciver::recivePacket() {
		animationStart = 0;
	}

	float PacketReciver::getX() {
		return x;
	}

	float PacketReciver::getZ() {
		return z;
	}
}
