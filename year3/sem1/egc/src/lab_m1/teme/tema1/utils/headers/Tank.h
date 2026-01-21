#pragma once

#include "components/simple_scene.h"
#include "lab_m1/teme/tema1/utils/headers/Terrain.h"

class TankBody;
class TankGun;
class GunProjectile;
class ProjectileTrajectory;
class TankBodyDecoratedDisk;

class Tank {
public:
	Tank(float health, float damage, float max_health);
	Tank(TankBody* body, float health, float damage, float max_health);
	~Tank();

	void setColors(glm::vec3 down_body_color, glm::vec3 body_color, glm::vec3 gun_color, glm::vec3 projectile_color, glm::vec3 trajectory_color);
	void setDownBodyColor(glm::vec3 color);
	void setBodyColor(glm::vec3 color);
	void setGunColor(glm::vec3 color);
	void setProjectileColor(glm::vec3 color);
	void setTrajectoryColor(glm::vec3 color);
	vector<Mesh*> getMeshes();
	float getWidth();
	float getHeight();
	float getRealWidth(float screen_x, float scale_to_screen);
	float getRealHeight(float screen_x, float scale_to_screen);
	TankGun* getGun();
	void setXPos(float x);
	void move(float x, Terrain &terrain, float tank_scale_to_screen);
	float getPosX(Terrain& terrain);
	float getPosY(Terrain& terrain);
	float getTheta(Terrain& terrain, float tank_scale_to_screen);
	glm::mat3 getRotationMatrix(Terrain& terrain, float tank_scale_to_screen);
	bool takeDamage(float damage); // -1 if needs to delete enemy, 1 if needs to delete tank
	bool isHitten(Terrain& terrain, float x, float y, float tank_scale, float bullet_radius);
	float getHealth();
	void setMaxHealth(float health);
	float getMaxHealth();
	string getTankDetails(int nr);

private:
	TankBody* body;
	TankGun* gun;
	float x_pos;
	float y_pos;
	float health, max_health;
};

class TankBody {
public:
	TankBody(float circle_resolution);
	virtual ~TankBody();

	void setColors(glm::vec3 down_body_color, glm::vec3 body_color);
	void setDownBodyColor(glm::vec3 color);
	void setBodyColor(glm::vec3 color);
	Mesh* getMesh();

protected:
	Mesh* mesh;
	glm::vec3 down_body_color;
	glm::vec3 body_color;
	float circle_resolution;

	virtual void updateMesh() const;
};

class TankBodyDecoratedDisk : public TankBody {
public:
	TankBodyDecoratedDisk(float circle_resolution);

	void updateMesh() const override;
};

class TankGun {
public:
	TankGun(float damage);
	~TankGun();

	void setColor(glm::vec3 gun_color);
	void setProjectileColor(glm::vec3 projectile_color);
	void setTrajectoryColor(glm::vec3 trajectory_color);
	Mesh* getMesh();
	Mesh* getShootAnimation();
	ProjectileTrajectory* getTrajectory();
	vector<GunProjectile*> getGunProjectiles();
	void setGunRadius(float gun_radius);
	float getGunRadius();
	void setTrajectory(float power, float gravity);
	void rotateGun(float delta_radius);
	void updateMesh();
	void shoot();
	void removeProjectile(GunProjectile* projectile);
	float getDamage();
	void setDamage(float damage);
	glm::mat3 getRotationMatrix();
	void update(float delta_time);

private:
	float damage;
	float gun_radius;
	float time_from_last_shoot;
	Mesh* mesh;
	Mesh* shoot_animation;
	glm::vec3 color;
	glm::vec3 projectile_color;
	vector<GunProjectile*> projectiles;
	ProjectileTrajectory* trajectory;
};

class GunProjectile {
public:
	GunProjectile(float power, float tank_angle, float gun_angle, float gravity, float x, float y, float damage, glm::vec3 color);
	~GunProjectile();

	Mesh* getMesh();
	float getX();
	float getY();
	float getTankAngle();
	float getGunAngle();
	void update(float deltaTime);
	float getBulletRadius();
	float getDamage();

private:
	Mesh* mesh;
	float power;
	float tank_angle, gun_angle;
	float gravity;
	float x, y;
	float v_x, v_y;
	float bullet_radius;
	float damage;
	glm::vec3 color;
	static float circle_resolution;

	void createMesh();
};

class ProjectileTrajectory {
public:
	ProjectileTrajectory(float power, float gravity, glm::vec3 color);
	~ProjectileTrajectory();

	void setColor(glm::vec3 color);
	Mesh* getMesh();
	float getX();
	float getY();
	float getPower();
	float getGravity();
	float getTankAngle();
	float getGunAngle();
	void setPower(float power);
	void updateMesh(float tank_angle, float gun_angle, float x, float y, float tank_real_height, float scale);

private:
	Mesh* mesh;
	float power;
	float tank_angle, gun_angle;
	float gravity;
	float x, y;
	glm::vec3 color;
};
