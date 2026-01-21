#include "lab_m1/teme/tema1/utils/headers/Tank.h"
#include "components/simple_scene.h"
#include "lab_m1/teme/tema1/utils/transform2D.h"

Tank::Tank(float health, float damage, float max_health)
	: health(health), max_health(max_health) {
	body = new TankBody(20);
	gun = new TankGun(damage);
	x_pos = 0;
	y_pos = 0;
}

Tank::Tank(TankBody* body, float health, float damage, float max_health)
	: body(body), health(health), max_health(max_health) {
	gun = new TankGun(damage);
	x_pos = 0;
	y_pos = 0;
}

Tank::~Tank() {
	if (body != nullptr) {
		delete body;
	}
	if (gun != nullptr) {
		delete gun;
	}
}

string Tank::getTankDetails(int nr) {
	string details = "Tank " + to_string(nr) +  " details:\n";
	details += "Health: " + to_string(health) + "|" + to_string(max_health) + "\n";
	details += "Damage: " + to_string(gun->getDamage()) + "\n";
	details += "Power: " + to_string(gun->getTrajectory()->getPower()) + "\n";
	return details;
}

void Tank::setColors(glm::vec3 down_body_color, glm::vec3 body_color, glm::vec3 gun_color, glm::vec3 projectile_color, glm::vec3 trajectory_color) {
	setDownBodyColor(down_body_color);
	setBodyColor(body_color);
	setGunColor(gun_color);
	setProjectileColor(projectile_color);
	setTrajectoryColor(trajectory_color);
}

void Tank::setDownBodyColor(glm::vec3 color) {
	body->setDownBodyColor(color);
}

void Tank::setBodyColor(glm::vec3 color) {
	body->setBodyColor(color);
}

void Tank::setGunColor(glm::vec3 color) {
	gun->setColor(color);
}

void Tank::setProjectileColor(glm::vec3 color) {
	gun->setProjectileColor(color);
}

void Tank::setTrajectoryColor(glm::vec3 color) {
	gun->setTrajectoryColor(color);
}

void Tank::setMaxHealth(float health) {
	this->health = (this->health / this->max_health) * health;
	this->max_health = health;
}

float Tank::getMaxHealth() {
	return max_health;
}

// x_pos is relative
void Tank::Tank::setXPos(float x_pos) {
	this->x_pos = x_pos;
}

void Tank::move(float x, Terrain& terrain, float tank_scale_to_screen) {
	if (x_pos + x >= 0 && x_pos + x <= terrain.getScale()) {
		float angle = getTheta(terrain, tank_scale_to_screen);
		if ((angle < 0 && x > 0) || (angle > 0 && x < 0)) {
			x *= 1 + abs(angle) * 0.6;
		} else {
			x *= (1 - abs(angle) * 0.6 > 0.2 ? 1 - abs(angle) * 0.6 : 0.2);
		}
		setXPos(x_pos + x);
	}
}

glm::mat3 Tank::getRotationMatrix(Terrain& terrain, float tank_scale_to_screen) {
	return transform2D::Rotate(getTheta(terrain, tank_scale_to_screen));
}

float Tank::getTheta(Terrain& terrain, float tank_scale_to_screen) {
	float view_x_min, view_x_max, view_y_min, view_y_max;
	terrain.getView(view_x_min, view_x_max, view_y_min, view_y_max);
	float tank_real_width = getRealWidth(view_x_max - view_x_min, tank_scale_to_screen);
	float tank_relative_width = tank_real_width / (view_x_max - view_x_min) * terrain.getScale();
	float theta, a_x, b_x, a_y, b_y;
	terrain.getRealCoordinates(x_pos - (tank_relative_width / 4), a_x, a_y);
	terrain.getRealCoordinates(x_pos + (tank_relative_width / 4), b_x, b_y);
	theta = atan2(b_y - a_y, b_x - a_x);
	return theta;
}

float Tank::getPosX(Terrain& terrain) {
	float x, y;
	terrain.getRealCoordinates(x_pos, x, y);
	return x;
}

float Tank::getPosY(Terrain& terrain) {
	float x, y;
	terrain.getRealCoordinates(x_pos, x, y);
	return y;
}

float Tank::getWidth() {
	return 16;
}

float Tank::getHeight() {
	return 5;
}

float Tank::getRealWidth(float screen_x, float scale_to_screen) {
	float scale = screen_x / scale_to_screen / getWidth();
	return getWidth() * scale;
}

float Tank::getRealHeight(float screen_x, float scale_to_screen) {
	float scale = screen_x / scale_to_screen / getWidth();
	return getHeight() * scale;
}

TankGun* Tank::getGun() {
	return gun;
}

vector<Mesh*> Tank::getMeshes() {
	vector<Mesh*> meshes;
	meshes.push_back(body->getMesh());
	meshes.push_back(gun->getMesh());
	meshes.push_back(gun->getTrajectory()->getMesh());
	return meshes;
}

bool Tank::takeDamage(float damage) {
	health -= damage;
	return health <= 0;
}

float Tank::getHealth() {
	return health;
}

bool Tank::isHitten(Terrain& terrain, float x, float y, float tank_scale, float bullet_radius) {
	if ((x - getPosX(terrain)) * (x - getPosX(terrain)) + 
		(y - getPosY(terrain) + (3.5 * tank_scale)) * (y - (getPosY(terrain) + 3.5 * tank_scale)) <=
		(5.5 * tank_scale + bullet_radius) * (5.5 * tank_scale + bullet_radius)) {
		return true;
	}
	return false;
}
