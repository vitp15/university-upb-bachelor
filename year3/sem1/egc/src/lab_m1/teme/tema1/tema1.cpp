#include "lab_m1/teme/tema1/tema1.h"
#include "lab_m1/teme/tema1/utils/transform2D.h"
#include <vector>
#include <iostream>

using namespace std;
using namespace m1;

void removeProjectiles(vector<GunProjectile*>& projectiles_to_remove, Tank* tank);

Tema1::Tema1() {
	terrain = nullptr;
	tank1 = nullptr;
	tank2 = nullptr;
	// bonus:
	// random terrain (reset pe r)
	// random tank colors on reset + random body decoration for tank2
	// go lower when up and faster when down
	// mouse control for trajectory and shot
	// tank upgrades (health, damage, power) (1,2,3 - 4,5,6 on ctrl+ on alt -)
	// animate bullet interacton with tank and with terrain
	// animate tank death
	// animated clouds
	// animate shoot
	// for more interesting gameplay, on T hide trajectory, and also can shoot only once per second
}

Tema1::~Tema1() {
	if (terrain != nullptr) {
		delete terrain;
	}
	if (tank1 != nullptr) {
		delete tank1;
	}
	if (tank2 != nullptr) {
		delete tank2;
	}
}

void Tema1::Init() {
	srand(time(0));
    resolution = window->GetResolution();
    auto camera = GetSceneCamera();
    camera->SetOrthographic(0, (float) resolution.x, 0, (float)resolution.y, 0.01f, 400);
    camera->SetPosition(glm::vec3(0, 0, 50));
    camera->SetRotation(glm::vec3(0, 0, 0));
    camera->Update();
    GetCameraInput()->SetActive(false);

	tank_scale_to_screen = 12;
	power = 270;
	gravity = 100;
	damage_radius = 0.3;
	epsilon = 1;
	allowed_distance = 14;
	bullet_damage = 10;
	tank_health = 70;
	see_trajectory = true;
	animation_duration = 0.15;

	vector<float> a = { 1.2, 0.6, 0.6 };
	vector<float> theta = { 1, 3.2, 0.5 };
	terrain = new Terrain(a, theta, 200, 11, -6, 7);
	terrain->updateColor(glm::vec3(0.612, 0.482, 0.086));
	terrain->setView(0, resolution.x, 0, resolution.y);
	terrain->updateMesh();

	tank1 = new Tank(tank_health, bullet_damage, tank_health);
	tank1->getGun()->setTrajectory(power, gravity);
	tank1->setColors(glm::vec3(0.047, 0.361, 0.067), glm::vec3(0.075, 0.678, 0.114), glm::vec3(0, 0, 0), glm::vec3(1, 0, 0), glm::vec3(1, 1, 1));
	tank1->getGun()->setGunRadius(M_PI / 8);
	tank1->setXPos(0.2 * terrain->getScale());

	TankBodyDecoratedDisk* tank_body_decorated_disk = new TankBodyDecoratedDisk(20);
	tank2 = new Tank(tank_body_decorated_disk, tank_health, bullet_damage, tank_health);
	tank2->getGun()->setTrajectory(power, gravity);
	tank2->setColors(glm::vec3(0.024, 0.012, 0.141), glm::vec3(0.184, 0.122, 0.851), glm::vec3(0.016, 0.012, 0.059), glm::vec3(0, 0, 0), glm::vec3(1, 1, 1));
	tank2->getGun()->setGunRadius(M_PI - M_PI / 8);
	tank2->setXPos(0.8 * terrain->getScale());

	cout << tank1->getTankDetails(1) << endl << tank2->getTankDetails(2) << endl;

	float tank_scale = (float)resolution.x / tank_scale_to_screen / tank1->getWidth();
	clouds.push_back(new Cloud(0 - 5.5 * tank_scale * 1.5, resolution.y * 0.9, 0, resolution.x, 15, tank_scale * 1.5, glm::vec3(1, 1, 1)));
	clouds.push_back(new Cloud(0 + resolution.x / 3, resolution.y * 0.75, 0, resolution.x, 20, tank_scale * 2, glm::vec3(0.9, 0.9, 0.9)));
	clouds.push_back(new Cloud(0 + resolution.x / 3 * 2, resolution.y * 0.85, 0, resolution.x, 25, tank_scale * 1.75, glm::vec3(0.8, 0.8, 0.8)));
}


void Tema1::FrameStart()
{
    // Clears the color buffer (using the previously set color) and depth buffer
    glClearColor(0.098, 0.945, 0.98, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::ivec2 resolution = window->GetResolution();
    // Sets the screen area where to draw
    glViewport(0, 0, resolution.x, resolution.y);
}


void Tema1::Update(float deltaTimeSeconds)
{
	RenderAnimations(deltaTimeSeconds);
	terrain->checkSlip(deltaTimeSeconds, epsilon, allowed_distance);
	RenderMesh(terrain->getMesh(), shaders["VertexColor"], glm::vec3(0, 0, 0), glm::vec3(1));
	if (tank1 != nullptr) {
		char res = RenderTank(tank1, tank2, deltaTimeSeconds);
		if (res == 1) {
			delete tank1;
			tank1 = nullptr;
		} else if (res == -1) {
			delete tank2;
			tank2 = nullptr;
		}
	}
	if (tank2 != nullptr) {
		char res = RenderTank(tank2, tank1, deltaTimeSeconds);
		if (res == 1) {
			delete tank2;
			tank2 = nullptr;
		} else if (res == -1) {
			delete tank1;
			tank1 = nullptr;
		}
	}
	RenderClouds(deltaTimeSeconds);
}

char Tema1::RenderTank(Tank *tank, Tank *enemy, float deltaTimeSeconds) {
	glm::mat3 modelMatrix = glm::mat3(1);
	float tank_width;
	float tank_scale;
	float tank_real_height;
	float scale = resolution.x / tank_scale_to_screen / tank1->getWidth();
	vector<GunProjectile*> projectiles_to_remove;
	tank_width = tank->getWidth();
	tank_scale = (float) resolution.x / tank_scale_to_screen / tank_width;
	tank_real_height = tank->getRealHeight(resolution.x, tank_scale_to_screen);
	modelMatrix *= transform2D::Translate(tank->getPosX(*terrain), tank->getPosY(*terrain) - 0.2 * tank_real_height);
	modelMatrix *= transform2D::Scale(tank_scale, tank_scale);
	modelMatrix *= tank->getRotationMatrix(*terrain, tank_scale_to_screen);
	tank->getGun()->update(deltaTimeSeconds);
	tank->getGun()->getTrajectory()->updateMesh(tank->getTheta(*terrain, tank_scale_to_screen), tank->getGun()->getGunRadius(),
		tank->getPosX(*terrain), tank->getPosY(*terrain), tank_real_height, scale);

	for (Mesh* mesh : tank->getMeshes()) {
		if (strcmp(mesh->GetMeshID(), "tank_body") == 0) {
			RenderMesh2D(mesh, shaders["VertexColor"], modelMatrix);
		}
		else if (strcmp(mesh->GetMeshID(), "tank_gun") == 0) {
			glm::mat3 modelMatrix1 = modelMatrix * tank->getGun()->getRotationMatrix();
			if (tank->getGun()->getShootAnimation() != nullptr) {
				RenderMesh2D(tank->getGun()->getShootAnimation(), shaders["VertexColor"], modelMatrix1);
			}
			RenderMesh2D(mesh, shaders["VertexColor"], modelMatrix1);
		}
	}
	for (GunProjectile* projectile : tank->getGun()->getGunProjectiles()) {
		projectile->update(deltaTimeSeconds);
		if (tank != nullptr && tank->isHitten(*terrain, projectile->getX(), projectile->getY() - 0.2 * tank_real_height,
			tank_scale, projectile->getBulletRadius() * tank_scale)) {
			animations.push_back(new ProjectileColision(projectile->getX(), projectile->getY(), animation_duration, tank_scale, tank_scale * 1.5,
				glm::vec3(1, 0, 0), glm::vec3(1, 0.5, 0)));
			if (tank->takeDamage(projectile->getDamage())) {
				projectiles_to_remove.push_back(projectile);
				animations.push_back(new TankDeath(tank->getPosX(*terrain), tank->getPosY(*terrain) + tank->getRealHeight(resolution.x, tank_scale_to_screen) * 0.5,
					animation_duration + 0.05, tank_scale, tank_scale * 2, glm::vec3(0.78, 0.239, 0), glm::vec3(0.949, 0.51, 0.157)));
				removeProjectiles(projectiles_to_remove, tank);
				return 1;
			}
			projectiles_to_remove.push_back(projectile);
		} else if (enemy != nullptr && enemy->isHitten(*terrain, projectile->getX(), projectile->getY() - 0.2 * tank_real_height,
			tank_scale, projectile->getBulletRadius() * tank_scale)) {
			animations.push_back(new ProjectileColision(projectile->getX(), projectile->getY(), animation_duration, tank_scale, tank_scale * 1.5,
				glm::vec3(1, 0, 0), glm::vec3(1, 0.5, 0)));
			if (enemy->takeDamage(projectile->getDamage())) {
				projectiles_to_remove.push_back(projectile);
				animations.push_back(new TankDeath(enemy->getPosX(*terrain), enemy->getPosY(*terrain) + enemy->getRealHeight(resolution.x, tank_scale_to_screen) * 0.5,
					animation_duration + 0.05, tank_scale, tank_scale * 2, glm::vec3(0.78, 0.239, 0), glm::vec3(0.949, 0.51, 0.157)));
				removeProjectiles(projectiles_to_remove, tank);
				return -1;
			}
			projectiles_to_remove.push_back(projectile);
		} else if (projectile->getX() < 0 || projectile->getX() > resolution.x) {
			projectiles_to_remove.push_back(projectile);
		} else if (terrain->checkCollision(projectile->getX(), projectile->getY() - 0.2 * tank_real_height, damage_radius, tank_scale, projectile->getBulletRadius())) {
			animations.push_back(new ProjectileColision(projectile->getX(), projectile->getY(), animation_duration, tank_scale, tank_scale * 1.5,
				glm::vec3(0.4, 0.2, 0), glm::vec3(0.7, 0.35, 0)));
			projectiles_to_remove.push_back(projectile);
		} else {
			glm::mat3 modelMatrix1 = glm::mat3(1);
			modelMatrix1 *= transform2D::Translate(projectile->getX(), projectile->getY() - 0.2 * tank_real_height);
			modelMatrix1 *= transform2D::Scale(tank_scale, tank_scale);
			RenderMesh2D(projectile->getMesh(), shaders["VertexColor"], modelMatrix1);
		}
	}
	if (see_trajectory && strcmp(tank->getMeshes()[2]->GetMeshID(), "projectile_trajectory") == 0) {
		RenderMesh2D(tank->getMeshes()[2], shaders["VertexColor"], glm::mat3(1));
	}
	removeProjectiles(projectiles_to_remove, tank);
	HealthBar health_bar = HealthBar(tank->getHealth(), tank->getMaxHealth(), glm::vec3(1, 0.714, 0), glm::vec3(1, 0.502, 0), glm::vec3(0.678, 0.678, 0.537));
	glm::mat3 modelMatrix1 = glm::mat3(1);
	modelMatrix1 *= transform2D::Translate(tank->getPosX(*terrain), tank->getPosY(*terrain) - 0.2 * tank_real_height + 15 * tank_scale);
	modelMatrix1 *= transform2D::Scale(tank_scale, tank_scale);
	RenderMesh2D(health_bar.getMesh(), shaders["VertexColor"], modelMatrix1);
	return 0;
}

void Tema1::RenderClouds(float deltaTimeSeconds) {
	for (Cloud* cloud : clouds) {
		cloud->update(deltaTimeSeconds);
		glm::mat3 modelMatrix = glm::mat3(1);
		modelMatrix *= transform2D::Translate(cloud->getX(), cloud->getY());
		modelMatrix *= transform2D::Scale(cloud->getScale(), cloud->getScale());
		RenderMesh2D(cloud->getMesh(), shaders["VertexColor"], modelMatrix);
	}
}

void Tema1::RenderAnimations(float deltaTimeSeconds) {
	vector<AnimationIncrease*> animations_ended;
	for (AnimationIncrease* animation : animations) {
		animation->update(deltaTimeSeconds);
		Mesh* mesh = animation->getMesh();
		if (mesh != nullptr) {
			glm::mat3 modelMatrix = animation->getAnimMatrix();
			RenderMesh2D(mesh, shaders["VertexColor"], modelMatrix);
		}
		else {
			animations_ended.push_back(animation);
		}
	}
	for (AnimationIncrease* animation : animations_ended) {
		auto it = std::find(animations.begin(), animations.end(), animation);
		if (it != animations.end()) {
			animations.erase(it);
		}
		if (animation != nullptr) {
			delete animation;
		}
	}
}

void Tema1::RestartGame() {
	vector<float> a = { ((float)10 + rand() % 5) / 10, ((float)3 + rand() % 5) / 10, ((float)3 + rand() % 5) / 10 };
	vector<float> theta = { ((float)8 + rand() % 5) / 10, ((float)25 + rand() % 10) / 10, ((float)3 + rand() % 7) / 10 };
	terrain = new Terrain(a, theta, 200, ((float)8 + rand() % 7), ((float)-7 + rand() % 3), ((float)5 + rand() % 4));
	terrain->updateColor(glm::vec3(0.612, 0.482, 0.086));
	terrain->setView(0, resolution.x, 0, resolution.y);
	terrain->updateMesh();

	if (tank1 != nullptr) {
		delete tank1;
	}
	tank1 = new Tank(tank_health, bullet_damage, tank_health);
	float randomFloat1 = ((float)0 + rand() % 700) / 1000;
	float randomFloat2 = ((float)0 + rand() % 700) / 1000;
	float randomFloat3 = ((float)0 + rand() % 700) / 1000;
	tank1->getGun()->setTrajectory(power, gravity);
	tank1->setColors(glm::vec3(randomFloat1, randomFloat2, randomFloat3), glm::vec3(randomFloat1 + 0.2, randomFloat2 + 0.2, randomFloat3 + 0.2),
		glm::vec3(0, 0, 0), glm::vec3(1, 0, 0), glm::vec3(1, 1, 1));
	tank1->getGun()->setGunRadius(M_PI / 8);
	tank1->setXPos(0.2 * terrain->getScale());

	if (tank2 != nullptr) {
		delete tank2;
	}
	TankBodyDecoratedDisk* tank_body_decorated_disk = new TankBodyDecoratedDisk(((float)7 + rand() % 35));
	tank2 = new Tank(tank_body_decorated_disk, tank_health, bullet_damage, tank_health);
	tank2->getGun()->setTrajectory(power, gravity);
	randomFloat1 = ((float)0 + rand() % 700) / 1000;
	randomFloat2 = ((float)0 + rand() % 700) / 1000;
	randomFloat3 = ((float)0 + rand() % 700) / 1000;
	tank2->setColors(glm::vec3(randomFloat1, randomFloat2, randomFloat3), glm::vec3(randomFloat1 + 0.2, randomFloat2 + 0.2, randomFloat3 + 0.2),
		glm::vec3(0, 0, 0), glm::vec3(0, 0, 0), glm::vec3(1, 1, 1));
	tank2->getGun()->setGunRadius(M_PI - M_PI / 8);
	tank2->setXPos(0.8 * terrain->getScale());

	for (Cloud* cloud : clouds) {
		delete cloud;
	}
	clouds.clear();
	int clouds_nr = 2 + rand() % 4;
	for (int i = 0; i < clouds_nr; i++) {
		float tank_scale = (float) resolution.x / tank_scale_to_screen / tank1->getWidth();
		float color_accent = ((float) 300 + rand() % 700) / 1000;
		float scale_cloud = ((float) 10 + rand() % 15) / 10;
		float time = ((float) 10 + rand() % 30);
		float pos_y = ((float) 70 + rand() % 25) / 100;
		float pos_x = ((float) 0 + rand() % 100) / 100;
		clouds.push_back(new Cloud(pos_x * resolution.x, resolution.y * pos_y, 0, resolution.x,
			time, tank_scale * scale_cloud, glm::vec3(color_accent, color_accent, color_accent)));
	}
}

void removeProjectiles(vector<GunProjectile*> &projectiles_to_remove, Tank* tank) {
	for (GunProjectile* projectile : projectiles_to_remove) {
		tank->getGun()->removeProjectile(projectile);
	}
}

void Tema1::FrameEnd()
{
}

void Tema1::OnInputUpdate(float deltaTime, int mods)
{
	if (window->KeyHold(GLFW_KEY_W) && tank1 != nullptr) {
		tank1->getGun()->rotateGun(deltaTime / 3 * M_PI);
	}
	if (window->KeyHold(GLFW_KEY_S) && tank1 != nullptr) {
		tank1->getGun()->rotateGun(-1 * deltaTime / 3 * M_PI);
	}
	if (window->KeyHold(GLFW_KEY_UP) && tank2 != nullptr) {
		tank2->getGun()->rotateGun(-1 * deltaTime / 3 * M_PI);
	}
	if (window->KeyHold(GLFW_KEY_DOWN) && tank2 != nullptr) {
		tank2->getGun()->rotateGun(deltaTime / 3 * M_PI);
	}
	if (window->KeyHold(GLFW_KEY_A) && tank1 != nullptr) {
		tank1->move(-1 * deltaTime / 15 * terrain->getScale(), *terrain, tank_scale_to_screen);
	}
	if (window->KeyHold(GLFW_KEY_D) && tank1 != nullptr) {
		tank1->move(deltaTime / 15 * terrain->getScale(), *terrain, tank_scale_to_screen);
	}
	if (window->KeyHold(GLFW_KEY_LEFT) && tank2 != nullptr) {
		tank2->move(-1 * deltaTime / 15 * terrain->getScale(), *terrain, tank_scale_to_screen);
	}
	if (window->KeyHold(GLFW_KEY_RIGHT) && tank2 != nullptr) {
		tank2->move(deltaTime / 15 * terrain->getScale(), *terrain, tank_scale_to_screen);
	}
}


void Tema1::OnKeyPress(int key, int mods)
{
	if (key == GLFW_KEY_SPACE && tank1 != nullptr) {
		tank1->getGun()->shoot();
	}
	if (key == GLFW_KEY_ENTER && tank2 != nullptr) {
		tank2->getGun()->shoot();
	}
	if (key == GLFW_KEY_T) {
		see_trajectory = !see_trajectory;
	}
	if (key == GLFW_KEY_R) {
		RestartGame();
	}
	if (key == GLFW_KEY_1 && tank1 != nullptr) {
		if (mods == GLFW_MOD_CONTROL) {
			tank1->setMaxHealth(tank1->getMaxHealth() + 10);
		} else if (mods == GLFW_MOD_ALT) {
			tank1->setMaxHealth(tank1->getMaxHealth() - 10);
		}
		cout << tank1->getTankDetails(1) << endl;
	}
	if (key == GLFW_KEY_2 && tank1 != nullptr) {
		if (mods == GLFW_MOD_CONTROL) {
			tank1->getGun()->setDamage(tank1->getGun()->getDamage() + 10);
		} else if (mods == GLFW_MOD_ALT) {
			tank1->getGun()->setDamage(tank1->getGun()->getDamage() - 10);
		}
		cout << tank1->getTankDetails(1) << endl;
	}
	if (key == GLFW_KEY_3 && tank1 != nullptr) {
		if (mods == GLFW_MOD_CONTROL) {
			tank1->getGun()->getTrajectory()->setPower(tank1->getGun()->getTrajectory()->getPower() + 10);
		} else if (mods == GLFW_MOD_ALT) {
			tank1->getGun()->getTrajectory()->setPower(tank1->getGun()->getTrajectory()->getPower() - 10);
		}
		cout << tank1->getTankDetails(1) << endl;
	}
	if (key == GLFW_KEY_4 && tank2 != nullptr) {
		if (mods == GLFW_MOD_CONTROL) {
			tank2->setMaxHealth(tank2->getMaxHealth() + 10);
		}
		else if (mods == GLFW_MOD_ALT) {
			tank2->setMaxHealth(tank2->getMaxHealth() - 10);
		}
		cout << tank2->getTankDetails(2) << endl;
	}
	if (key == GLFW_KEY_5 && tank2 != nullptr) {
		if (mods == GLFW_MOD_CONTROL) {
			tank2->getGun()->setDamage(tank2->getGun()->getDamage() + 10);
		}
		else if (mods == GLFW_MOD_ALT) {
			tank2->getGun()->setDamage(tank2->getGun()->getDamage() - 10);
		}
		cout << tank2->getTankDetails(2) << endl;
	}
	if (key == GLFW_KEY_6 && tank2 != nullptr) {
		if (mods == GLFW_MOD_CONTROL) {
			tank2->getGun()->getTrajectory()->setPower(tank2->getGun()->getTrajectory()->getPower() + 10);
		}
		else if (mods == GLFW_MOD_ALT) {
			tank2->getGun()->getTrajectory()->setPower(tank2->getGun()->getTrajectory()->getPower() - 10);
		}
		cout << tank2->getTankDetails(2) << endl;
	}
}

void Tema1::OnKeyRelease(int key, int mods)
{
}


void Tema1::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
	float sensivityOX = 0.001f;
	float sensivityOY = 0.001f;
	if (window->MouseHold(GLFW_MOUSE_BUTTON_LEFT) && tank1 != nullptr) {
		tank1->getGun()->rotateGun(deltaX * sensivityOX * M_PI);
	}
	if (window->MouseHold(GLFW_MOUSE_BUTTON_RIGHT) && tank2 != nullptr) {
		tank2->getGun()->rotateGun(deltaX * sensivityOX * M_PI);
	}
}


void Tema1::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
	if (mods == GLFW_MOD_CONTROL) {
		if (button == 1 && tank1 != nullptr) {
			tank1->getGun()->shoot();
		}
		if (button == 2 && tank2 != nullptr) {
			tank2->getGun()->shoot();
		}
	}
}


void Tema1::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
}


void Tema1::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
}


void Tema1::OnWindowResize(int width, int height)
{
}
