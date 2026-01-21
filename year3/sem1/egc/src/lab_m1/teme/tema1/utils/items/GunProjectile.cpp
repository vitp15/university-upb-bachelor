#include "lab_m1/teme/tema1/utils/headers/Tank.h"
#include "components/simple_scene.h"
#include "lab_m1/teme/tema1/utils/transform2D.h"

float GunProjectile::circle_resolution = 10;

GunProjectile::GunProjectile(float power, float tank_angle, float gun_angle, float gravity, float x, float y, float damage, glm::vec3 color)
	: power(power), tank_angle(tank_angle), gun_angle(gun_angle), gravity(gravity), color(color), damage(damage), x(x), y(y) {
	mesh = new Mesh("gun_projectile");
	v_x = power * cos(gun_angle + tank_angle);
	v_y = power * sin(gun_angle + tank_angle);
	bullet_radius = 0.5;
	createMesh();
}

GunProjectile::~GunProjectile() {
}

void GunProjectile::createMesh() {
	vector<VertexFormat> vertices;
	vector<unsigned int> indices;
	float scale = 1;
	float step = scale / circle_resolution;
	for (int i = 0; i <= circle_resolution; i++) {
		float x = bullet_radius * cos(i * step / scale * M_PI);
		float y = bullet_radius * sin(i * step / scale * M_PI);
		vertices.push_back(VertexFormat(glm::vec3(x, y, 0), color));
		vertices.push_back(VertexFormat(glm::vec3(x, -y, 0), color));
	}
	for (int i = 0; i < circle_resolution; i++) {
		indices.push_back(2 * i);
		indices.push_back(2 * i + 1);
		indices.push_back(2 * i + 3);
		indices.push_back(2 * i);
		indices.push_back(2 * i + 3);
		indices.push_back(2 * i + 2);
	}
	mesh->ClearData();
	mesh->InitFromData(vertices, indices);
}

float GunProjectile::getBulletRadius() {
	return bullet_radius;
}

Mesh* GunProjectile::getMesh() {
	return mesh;
}

float GunProjectile::getX() {
	return x;
}

float GunProjectile::getY() {
	return y;
}

float GunProjectile::getTankAngle() {
	return tank_angle;
}

float GunProjectile::getGunAngle() {
	return gun_angle;
}

void GunProjectile::update(float deltaTime) {
	// v_x -= (gravity * deltaTime * 3); // a negative v_x will make projectile to go back on X axes that is not ok
	v_x -= (gravity * deltaTime * 0.5);
	if (v_x < 0 && tank_angle + gun_angle >= 0 && tank_angle + gun_angle <= M_PI / 2) {
		v_x = 0;
	} else if (v_x > 0 && tank_angle + gun_angle >= M_PI / 2 && tank_angle + gun_angle <= M_PI) {
		v_x = 0;
	}
	v_y -= (gravity * deltaTime * 3);
	x += (v_x * deltaTime * 3);
	y += (v_y * deltaTime * 3);
}

float GunProjectile::getDamage() {
	return damage;
}
