#include "lab_m1/teme/tema1/utils/headers/Tank.h"
#include "components/simple_scene.h"
#include "lab_m1/teme/tema1/utils/transform2D.h"

void addFirstAnimation(vector<VertexFormat> &vertices, vector<unsigned int> &indices);
void addSecondAnimation(vector<VertexFormat> &vertices, vector<unsigned int> &indices);
void addThirdAnimation(vector<VertexFormat> &vertices, vector<unsigned int> &indices);

TankGun::TankGun(float damage)
	:damage(damage) {
	mesh = new Mesh("tank_gun");
	shoot_animation = new Mesh("shoot_animation");
	color = glm::vec3(0, 0, 0);
	projectile_color = glm::vec3(1, 1, 1);
	trajectory = nullptr;
	gun_radius = M_PI / 2;
	time_from_last_shoot = 1;
	setGunRadius(gun_radius);
	updateMesh();
}

TankGun::~TankGun() {
	if (trajectory != nullptr) {
		delete trajectory;
	}
}

void TankGun::setColor(glm::vec3 gun_color) {
	color = gun_color;
	updateMesh();
}

float TankGun::getDamage() {
	return damage;
}

void TankGun::setDamage(float damage) {
	this->damage = damage;
}

void TankGun::setProjectileColor(glm::vec3 projectile_color) {
	this->projectile_color = projectile_color;
}

void TankGun::setTrajectoryColor(glm::vec3 trajectory_color) {
	trajectory->setColor(trajectory_color);
}

void TankGun::setGunRadius(float gun_radius) {
	this->gun_radius = gun_radius;
	if (this->gun_radius < 0) {
		this->gun_radius = 0;
	}
	if (this->gun_radius > M_PI) {
		this->gun_radius = M_PI;
	}
}

float TankGun::getGunRadius() {
	return gun_radius;
}

void TankGun::rotateGun(float delta_radius) {
	gun_radius += delta_radius;
	if (gun_radius < 0) {
		gun_radius = 0;
	}
	if (gun_radius > M_PI) {
		gun_radius = M_PI;
	}
}

void TankGun::updateMesh() {
	vector<VertexFormat> vertices = {
		VertexFormat(glm::vec3(0, -0.5, 0), color),
		VertexFormat(glm::vec3(7, -0.5, 0), color),
		VertexFormat(glm::vec3(7, 0.5, 0), color),
		VertexFormat(glm::vec3(0, 0.5, 0), color)
	};
	vector<unsigned int> indices = {
		0, 1, 2,
		0, 2, 3
	};
	mesh->ClearData();
	mesh->InitFromData(vertices, indices);
}

glm::mat3 TankGun::getRotationMatrix() {
	return transform2D::Translate(0, 5) * transform2D::Rotate(gun_radius);
}

Mesh* TankGun::getMesh() {
	return mesh;
}

vector<GunProjectile*> TankGun::getGunProjectiles() {
	return projectiles;
}

void TankGun::shoot() {
	if (time_from_last_shoot >= 1) {
		time_from_last_shoot = 0;
		projectiles.push_back(new GunProjectile(trajectory->getPower(), trajectory->getTankAngle(), trajectory->getGunAngle(),
			trajectory->getGravity(), trajectory->getX(), trajectory->getY(), damage, projectile_color));
	}
}

void TankGun::update(float delta_time) {
	time_from_last_shoot += delta_time;
}

Mesh* TankGun::getShootAnimation() {
	if (time_from_last_shoot <= 0.2) {
		vector<VertexFormat> vertices;
		vector<unsigned int> indices;
		shoot_animation->ClearData();
		if (time_from_last_shoot <= 0.18) {
			addFirstAnimation(vertices, indices);
		}
		if (time_from_last_shoot >= 0.06 && time_from_last_shoot <= 0.19) {
			addSecondAnimation(vertices, indices);
		}
		if (time_from_last_shoot >= 0.12) {
			addThirdAnimation(vertices, indices);
		}
		shoot_animation->InitFromData(vertices, indices);
		return shoot_animation;
	} else {
		return nullptr;
	}
}

void addFirstAnimation(vector<VertexFormat> &vertices, vector<unsigned int> &indices) {
	int start_idx = vertices.size();
	vertices.push_back(VertexFormat(glm::vec3(6, -1, 0), glm::vec3(0.5, 0.5, 0.5)));
	vertices.push_back(VertexFormat(glm::vec3(6, -1.5, 0), glm::vec3(0, 0, 0)));
	vertices.push_back(VertexFormat(glm::vec3(6.5, -1, 0), glm::vec3(0.7, 0.7, 0.7)));

	vertices.push_back(VertexFormat(glm::vec3(8.5, 1.5, 0), glm::vec3(1, 0, 0)));
	vertices.push_back(VertexFormat(glm::vec3(9, 1, 0), glm::vec3(1, 0.5, 0)));
	vertices.push_back(VertexFormat(glm::vec3(9, 1.5, 0), glm::vec3(1, 1, 0)));
	for (int i = 0; i < 9; i++) {
		indices.push_back(start_idx + i);
	}
}

void addSecondAnimation(vector<VertexFormat> &vertices, vector<unsigned int> &indices) {
	int start_idx = vertices.size();
	vertices.push_back(VertexFormat(glm::vec3(6.5, 1.5, 0), glm::vec3(0.5, 0.5, 0.5)));
	vertices.push_back(VertexFormat(glm::vec3(7, 1, 0), glm::vec3(0.7, 0.7, 0.7)));
	vertices.push_back(VertexFormat(glm::vec3(7, 1.5, 0), glm::vec3(0, 0, 0)));

	vertices.push_back(VertexFormat(glm::vec3(7, -1.5, 0), glm::vec3(1, 0, 0)));
	vertices.push_back(VertexFormat(glm::vec3(8, -1.5, 0), glm::vec3(1, 0.5, 0)));
	vertices.push_back(VertexFormat(glm::vec3(8, -0.5, 0), glm::vec3(1, 1, 0)));

	for (int i = 0; i < 9; i++) {
		indices.push_back(start_idx + i);
	}
}

void addThirdAnimation(vector<VertexFormat> &vertices, vector<unsigned int> &indices) {
	int start_idx = vertices.size();
	vertices.push_back(VertexFormat(glm::vec3(8, 0.5, 0), glm::vec3(0.5, 0.5, 0.5)));
	vertices.push_back(VertexFormat(glm::vec3(8, 0, 0), glm::vec3(0.7, 0.7, 0.7)));
	vertices.push_back(VertexFormat(glm::vec3(8.5, 0.5, 0), glm::vec3(0, 0, 0)));

	vertices.push_back(VertexFormat(glm::vec3(7, 0.5, 0), glm::vec3(1, 0, 0)));
	vertices.push_back(VertexFormat(glm::vec3(7, 0, 0), glm::vec3(1, 1, 0)));
	vertices.push_back(VertexFormat(glm::vec3(7.5, 0.5, 0), glm::vec3(1, 0.5, 0)));

	vertices.push_back(VertexFormat(glm::vec3(7.5, 1.5, 0), glm::vec3(1, 0, 0)));
	vertices.push_back(VertexFormat(glm::vec3(8, 1.5, 0), glm::vec3(1, 0.5, 0)));
	vertices.push_back(VertexFormat(glm::vec3(8, 2, 0), glm::vec3(1, 1, 0)));

	for (int i = 0; i < 9; i++) {
		indices.push_back(start_idx + i);
	}
}

ProjectileTrajectory* TankGun::getTrajectory() {
	return trajectory;
}

void TankGun::setTrajectory(float power, float gravity) {
	if (trajectory != nullptr) {
		delete trajectory;
	}
	trajectory = new ProjectileTrajectory(power, gravity, projectile_color);
}

void TankGun::removeProjectile(GunProjectile* projectile) {
	auto it = std::find(projectiles.begin(), projectiles.end(), projectile);
	if (it != projectiles.end()) {
		projectiles.erase(it);
	}
	if (projectile != nullptr) {
		delete projectile;
	}
}
