#include "lab_m1/teme/tema1/utils/headers/Tank.h"
#include "components/simple_scene.h"
#include "lab_m1/teme/tema1/utils/transform2D.h"

ProjectileTrajectory::ProjectileTrajectory(float power, float gravity, glm::vec3 color)
	: power(power), gravity(gravity), color(color) {
	mesh = new Mesh("projectile_trajectory");
	tank_angle = 0;
	gun_angle = 0;
	x = 0;
	y = 0;
}

ProjectileTrajectory::~ProjectileTrajectory() {
}

void ProjectileTrajectory::setColor(glm::vec3 color) {
	if (this != nullptr) {
		this->color = color;
	}
}

float ProjectileTrajectory::getPower() {
	return power;
}

void ProjectileTrajectory::setPower(float power) {
	this->power = power;
}

void ProjectileTrajectory::updateMesh(float tank_angle, float gun_angle, float x, float y, float tank_real_height, float scale) {
	float v_x_initial = power * cos(gun_angle + tank_angle);
	float v_y_initial = power * sin(gun_angle + tank_angle);
	this->tank_angle = tank_angle;
	this->gun_angle = gun_angle;

	/*glm::mat3 modelMatrix = glm::mat3(1);
	modelMatrix *= transform2D::Translate(x, y);
	modelMatrix *= transform2D::Scale(scale, scale);
	modelMatrix *= transform2D::Rotate(tank_angle);
	modelMatrix *= transform2D::Translate(0, 5);
	modelMatrix *= transform2D::Rotate(gun_angle);
	modelMatrix *= transform2D::Translate(7, 0);
	glm::vec3 a = { 0, 0, 1 };
	a = modelMatrix * a;
	this->x = a[0];
	this->y = a[1];*/  // also working - same things

	float x_copy;
	this->x = 7;
	this->y = 0;
	x_copy = this->x;
	this->x = this->x * cos(this->gun_angle) - this->y * sin(this->gun_angle);
	this->y = x_copy * sin(this->gun_angle) + this->y * cos(this->gun_angle);
	this->y += 5;
	x_copy = this->x;
	this->x = this->x * cos(this->tank_angle) - this->y * sin(this->tank_angle);
	this->y = x_copy * sin(this->tank_angle) + this->y * cos(this->tank_angle);
	this->x *= scale;
	this->y *= scale;
	this->x += x;
	this->y += y;

	vector<VertexFormat> vertices;
	vector<unsigned int> indices;
	float width = 0.2 / 2 * scale;
	vertices.push_back(VertexFormat(glm::vec3(this->x, this->y + width - 0.2 * tank_real_height, 0), color));
	float total_time = 4;
	float step = 0.01;
	for (float delta_time = 0; delta_time <= total_time; delta_time += step) {
		float v_x = v_x_initial - gravity / 2 * delta_time * 0.5;
		if (v_x < 0 && tank_angle + gun_angle >= 0 && tank_angle + gun_angle <= M_PI / 2) {
			v_x = 0;
		}
		else if (v_x > 0 && tank_angle + gun_angle >= M_PI / 2 && tank_angle + gun_angle <= M_PI) {
			v_x = 0;
		}
		float v_y = v_y_initial - gravity / 2 * delta_time * 3;
		float x_point = this->x + v_x * delta_time * 3;
		float y_point = this->y - 0.2 * tank_real_height + v_y * delta_time * 3;
		vertices.push_back(VertexFormat(glm::vec3(x_point - width, y_point - width, 0), color));
		vertices.push_back(VertexFormat(glm::vec3(x_point + width, y_point + width, 0), color));
		if (delta_time == total_time) {
			vertices.push_back(VertexFormat(glm::vec3(x_point + width, y_point - width, 0), color));
		}
	}
	int i;
	for (float delta_time = 0, i = 0; delta_time <= total_time; delta_time += step, i++) {
		indices.push_back(2 * i);
		indices.push_back(2 * i + 1);
		indices.push_back(2 * i + 2);
		indices.push_back(2 * i + 1);
		indices.push_back(2 * i + 3);
		indices.push_back(2 * i + 2);
	}
	mesh->ClearData();
	mesh->InitFromData(vertices, indices);
}

//void GunProjectile::update(float deltaTime) {
//	// v_x -= (gravity * deltaTime * 3); // a negative v_x will make projectile to go back on X axes that is not ok
//	v_x -= (gravity * deltaTime * 0.5);
//	if (v_x < 0 && tank_angle + gun_angle >= 0 && tank_angle + gun_angle <= M_PI / 2) {
//		v_x = 0;
//	}
//	else if (v_x > 0 && tank_angle + gun_angle >= M_PI / 2 && tank_angle + gun_angle <= M_PI) {
//		v_x = 0;
//	}
//	v_y -= (gravity * deltaTime * 3);
//	x += (v_x * deltaTime * 3);
//	y += (v_y * deltaTime * 3);
//}


Mesh* ProjectileTrajectory::getMesh() {
	return mesh;
}

float ProjectileTrajectory::getX() {
	return x;
}

float ProjectileTrajectory::getY() {
	return y;
}

float ProjectileTrajectory::getTankAngle() {
	return tank_angle;
}

float ProjectileTrajectory::getGunAngle() {
	return gun_angle;
}

float ProjectileTrajectory::getGravity() {
	return gravity;
}
