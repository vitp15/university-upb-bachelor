#include "lab_m1/teme/tema2/utils/headers/Indicator.h"
#include "lab_m1/teme/tema2/utils/primitive.h"
#include "lab_m1/teme/tema2/utils/utils.h"
#include "lab_m1/teme/tema2/tema2.h"
#include "lab_m1/teme/tema2/utils/transform3D.h"

using namespace std;
using namespace glm;
using namespace transform3D;

namespace tema2 {
	Indicator::Indicator(vec3 color, float x, float z, vec3 destinationPos)
		: color(color), x(x), z(z), destinationPos(destinationPos) {
		main = new Mesh("indicator");
		initCube(main, color);
	}

	Indicator::~Indicator() {
	}

	void Indicator::draw(m1::Tema2* scene, vec3 sourcePos, vec3 droneForward) {
		vec3 direction = destinationPos - sourcePos;
		float angle = atan2(direction.x, direction.z);
		float forwardAngle = atan2(droneForward.x, droneForward.z);
		forwardAngle += M_PI; // because forward is to -1 on oz
		angle += M_PI;
		scene->RenderIndicatorMeshWithColor(main, color, RotateOY(angle - forwardAngle) * Scale(1, 0.1, 6));
		scene->RenderIndicatorMeshWithColor(main, color, RotateOY(angle - forwardAngle) * Translate(-0.3, 0, -3) * RotateOY(-3 * M_PI / 4) * Translate(0, 0, -1.5) * Scale(1, 0.1, 3));
		scene->RenderIndicatorMeshWithColor(main, color, RotateOY(angle - forwardAngle) * Translate(0.3, 0, -3) * RotateOY(3 * M_PI / 4) * Translate(0, 0, -1.5) * Scale(1, 0.1, 3));
	}

	void Indicator::setColor(vec3 color) {
		this->color = color;
	}

	void Indicator::setDestinationPos(vec3 destinationPos) {
		this->destinationPos = destinationPos;
	}
}
