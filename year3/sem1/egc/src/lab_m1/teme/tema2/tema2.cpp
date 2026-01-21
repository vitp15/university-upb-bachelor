#include "lab_m1/teme/tema2/tema2.h"
#include <vector>
#include <string>
#include <iostream>

using namespace std;
using namespace m1;
using namespace tema2;

Tema2::Tema2()
{
    // Main: 150
    // drone control - 30
    // object generation - 45
    // detect and response to collisions - 40
    // terrain - 35
    
    // From race game: 35
	// checkpoints - 15
    // timer -10
    // diffeent color for next gate/checkpoint - 10
    // indicator (20? but they also exst in deliver game...)

    // From delivery game: 75
    // third person camera - 5
    // collect and deliver object - 20
    // UI (minmap, indicator, deliver point) - 45
    // score and feedback for deliver - 5

	// From shooter game: 30
    // shooting sistem - 30
    // feedback and response for hit?

    // Others: 40
    // Acro - 20
	// fog shader for objects - 10
	// shader terrain color variation on height - 10
    // damage system at impact - collision??

	// Total: min 330
}


Tema2::~Tema2()
{
    delete camera;
    delete droneCamera;
    delete cameraExplore;
    delete minMapCamera;
    delete indicatorCamera;
    delete terrain;
    delete drone;
    delete packet;
    delete packetReciver;
    delete indicator;
    delete textRenderer;
    delete timer;
    delete message;
    delete textRenderer1;
	Clear();
}

void Tema2::Clear() {
    for (Gate* gate : gates) {
        delete gate;
    }
    gates.clear();
    for (Obstacle* obstacle : obstacles) {
        delete obstacle;
    }
	obstacles.clear();
	for (Projectile* projectile : projectiles) {
		delete projectile;
	}
	projectiles.clear();
	for (Packet* bonus : bonuses) {
		delete bonus;
	}
	bonuses.clear();
}

void Tema2::Init()
{
	srand(time(0));
    resolution = window->GetResolution();
	obstacleCount = 400;
	gatesCount = 5;
	currentGate = 0;
    pause = false;
    projectileLife = 3;
    projectileSpeed = 40;
	projectileColor = vec3(1, 0, 0);

    droneCamera = new Camera();
    droneCamera->Set(glm::vec3(0, 2, 3.5f), glm::vec3(0, 1, 0), glm::vec3(0, 1, 0));
    cameraExplore = new Camera();
	cameraExplore->Set(glm::vec3(0, 2, 3.5f), glm::vec3(0, 1, 0), glm::vec3(0, 1, 0));
    camera = droneCamera;
	minMapCamera = new Camera();
	minMapCamera->Set(glm::vec3(0, 40, 3.5f), glm::vec3(0, 2, 3.5f), glm::vec3(0, 0, -1));
    mainProjectionMatrix = glm::perspective(RADIANS(75), window->props.aspectRatio, 0.01f, 600.0f);
	miniViewportArea = ViewportArea(resolution.x - resolution.x / 4.f, resolution.y - resolution.y / 4.f,
        resolution.x / 4.f, resolution.y / 4.f);
    minMapProjectionMatrix = glm::ortho(-50.f, 50.f,
        -50.f * ((float) miniViewportArea.height / miniViewportArea.width), 50.f * ((float) miniViewportArea.height / miniViewportArea.width), 0.01f, 50.0f);
	indicatorCamera = new Camera();
	indicatorCamera->Set(glm::vec3(0, 2, 0), glm::vec3(0, 0, 0), glm::vec3(0, 0, -1));
    indicatorViewportArea = ViewportArea(3 * resolution.x / 8, 0, resolution.x / 4, resolution.y / 4);
    indicatorProjectionMatrix = glm::ortho(-10.f, 10.f
        , -10.f * ((float)indicatorViewportArea.height / indicatorViewportArea.width), 10.f * ((float)indicatorViewportArea.height / indicatorViewportArea.width), 0.01f, 3.0f);

	terrain = new Terrain(-200, 200, -200, 200, 400, 400);
	drone = new Drone(window->props.selfDir, vec3(0.5, 0.5, 0.5), vec3(0, 0, 0), vec3(0, 0, 1), 0.2, 1, 4);
    drone->setSeePacket(camera->thirdCamera);
	packet = new Packet(vec3(0, 0, 1), 210, 1, 210);
	packetReciver = new PacketReciver(vec3(0, 0, 0.5), 0, 0, vec3(0, 1, 0), vec3(0, 0, 1), 2);
	indicator = new Indicator(vec3(0, 0, 1), 0, 0, vec3(0));

    textRenderer = new gfxc::TextRenderer(window->props.selfDir, resolution.x, resolution.y);
    textRenderer1 = new gfxc::TextRenderer(window->props.selfDir, resolution.x, resolution.y);
    textRenderer->Load(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::FONTS, "Hack-Bold.ttf"), 72);
    textRenderer1->Load(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::FONTS, "Hack-Bold.ttf"), 172);
	textColor = vec3(1, 1, 1);
	timer = new Timer(240);
	message = new Message(1.5);

    {
        Shader* shader = new Shader("TerrainShader");
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "teme/tema2/utils/shaders", "terrain", "VertexShader.glsl"), GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "teme/tema2/utils/shaders", "terrain", "FragmentShader.glsl"), GL_FRAGMENT_SHADER);
        shader->CreateAndLink();
        shaders[shader->GetName()] = shader;
    }
    {
        Shader* shader = new Shader("UniformColor");
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "teme/tema2/utils/shaders", "uniform_color", "VertexShader.glsl"), GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "teme/tema2/utils/shaders", "uniform_color", "FragmentShader.glsl"), GL_FRAGMENT_SHADER);
        shader->CreateAndLink();
        shaders[shader->GetName()] = shader;
    }

    generatePacket();
	generateGates();
    generateBonuses();
    generateObstacles();
    timer->start();
}


void Tema2::FrameStart()
{
    if (window->GetResolution() != resolution) {
        resolution = window->GetResolution();
        miniViewportArea = ViewportArea(resolution.x - resolution.x / 4.f, resolution.y - resolution.y / 4.f,
            resolution.x / 4.f, resolution.y / 4.f);
        indicatorViewportArea = ViewportArea(3 * resolution.x / 8, 0, resolution.x / 4, resolution.y / 4);
        delete textRenderer;
        delete textRenderer1;
        textRenderer = new gfxc::TextRenderer(window->props.selfDir, resolution.x, resolution.y);
        textRenderer1 = new gfxc::TextRenderer(window->props.selfDir, resolution.x, resolution.y);
        textRenderer->Load(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::FONTS, "Hack-Bold.ttf"), 72);
        textRenderer1->Load(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::FONTS, "Hack-Bold.ttf"), 172);
    }
    glClearColor(0.137, 0.584, 0.6, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Tema2::FrameStart(ViewportArea viewportArea) {
    glViewport(viewportArea.x, viewportArea.y, viewportArea.width, viewportArea.height);
}

void Tema2::FrameStart(ViewportArea viewportArea, vec4 backgroundColor) {
	glViewport(viewportArea.x, viewportArea.y, viewportArea.width, viewportArea.height);

    glEnable(GL_SCISSOR_TEST);
    glScissor(viewportArea.x, viewportArea.y, viewportArea.width, viewportArea.height);

    // Clears the color buffer (using the previously set color) and depth buffer
    glClearColor(backgroundColor.x, backgroundColor.y, backgroundColor.z, backgroundColor.a);
    glClear(GL_COLOR_BUFFER_BIT); // DEPTH_BUFFER are cleared in frameEND
    glDisable(GL_SCISSOR_TEST);
}


void Tema2::Update(float deltaTimeSeconds)
{
    if (!pause) {
        message->update(deltaTimeSeconds);
        droneCamera->moveUpdate(deltaTimeSeconds, drone->getSpeed());
        packetReciver->update(deltaTimeSeconds);
        for (Projectile* projectile : projectiles) {
            projectile->updateProjectile(deltaTimeSeconds);
        }
        detectCollisions();
		detectProjectilesCollision();
        if (timer->isActive()) {
            if (currentGate < gates.size()) {
                timer->addSeconds(deltaTimeSeconds);
            }
            checkPacketRecive();
            checkPacketCollision();
            checkGatePass();
        }
    }

    FrameStart(ViewportArea(0, 0, resolution.x, resolution.y), vec4(0.137, 0.584, 0.6, 1));
    RenderMainScene(deltaTimeSeconds);
    RenderTimer();
    RenderGameStatus();
    RenderMessage();
    RenderPause();
    FrameEnd(camera, mainProjectionMatrix);

    if (currentGate < gates.size()) {
        FrameStart(indicatorViewportArea);
        RenderIndicator(deltaTimeSeconds);
        FrameEnd(indicatorCamera, indicatorProjectionMatrix);
    }

    FrameStart(miniViewportArea, vec4(0));
	RenderMinMap(deltaTimeSeconds);
	FrameEnd(minMapCamera, minMapProjectionMatrix);
}


void Tema2::FrameEnd()
{
    glClear(GL_DEPTH_BUFFER_BIT); // let it be if someone dont use frameEnd after rendering scene...
}

void Tema2::FrameEnd(Camera* camera, mat4 projectionMatrix) {
	// DrawCoordinateSystem(camera->GetViewMatrix(), projectionMatrix);
	glClear(GL_DEPTH_BUFFER_BIT);
}

void Tema2::RenderMainScene(float deltaTimeSeconds) {
    RenderMesh(terrain->getMesh(), shaders["TerrainShader"], glm::mat4(1));
    drone->drawDrone(this, droneCamera, deltaTimeSeconds);
    for (Gate* gate : gates) {
        gate->drawObstacle(this);
    }
    for (Obstacle* obstacle : obstacles) {
        obstacle->drawObstacle(this);
    }
	for (Packet* bonus : bonuses) {
		bonus->drawObstacle(this);
	}
	for (Projectile* projectile : projectiles) {
		projectile->drawProjectile(this);
	}
    packetReciver->drawObstacle(this);
    packet->drawObstacle(this);
}

void Tema2::RenderMinMap(float deltaTimeSeconds) {
    minMapCamera->Set(glm::vec3(droneCamera->position.x, 40, droneCamera->position.z), glm::vec3(droneCamera->position.x, 2, droneCamera->position.z), droneCamera->forward);
    RenderMinMapMesh(terrain->getMesh(), shaders["TerrainShader"], glm::mat4(1));
    drone->drawMinMapDrone(this, droneCamera);
    for (Gate* gate : gates) {
        gate->drawMinMapObstacle(this);
    }
    for (Obstacle* obstacle : obstacles) {
        obstacle->drawMinMapObstacle(this);
    }
    for (Packet* bonus : bonuses) {
        bonus->drawMinMapObstacle(this);
    }
    packetReciver->drawMinMapObstacle(this);
    packet->drawMinMapObstacle(this);
}

void Tema2::RenderIndicator(float deltaTimeSeconds) {
	indicator->draw(this, droneCamera->position, droneCamera->forward);
}

void Tema2::RenderTimer() {
	if (!timer->isActive()) {
		textColor = vec3(1, 0, 0);
	}
	textRenderer->RenderText(timer->toString(), resolution.x / 2 - 107, 10.0f, 1.0f, textColor);
}

void Tema2::RenderGameStatus() {
    if (currentGate >= gates.size()) {
        textRenderer1->RenderText("Game Won", resolution.x / 2 - getXFrom1900(450, resolution.x),
            resolution.y / 2 - getYFrom980(100, resolution.y), 1.0f, vec3(0, 1, 0));
    } else if(!timer->isActive() && currentGate <= gates.size()) {
        textRenderer1->RenderText("Game Over", resolution.x / 2 - getXFrom1900(450, resolution.x),
            resolution.y / 2 - getYFrom980(100, resolution.y), 1.0f, vec3(1, 0, 0));
    }
}

void Tema2::RenderPause() {
    if (pause) {
        textRenderer1->RenderText("Pause", resolution.x / 2 - getXFrom1900(250, resolution.x),
            resolution.y / 2 - getYFrom980(100, resolution.y), 1.0f, vec3(1, 1, 1));
    }
}

void Tema2::RenderMessage() {
	if (message->isActive()) {
		textRenderer->RenderText(message->getMessage(), resolution.x / 2 - message->getMinusX(),
            resolution.y / 2 - message->getMinusY(), 1.0f, vec3(1, 1, 1));
	}
}

void Tema2::checkPacketCollision() {
	if (packet->getExist() && packet->collisionSphere(camera->position, drone->getColiderRadius()) != vec3(-1)) {
		packet->setExist(false);
		indicator->setColor(packetReciver->getColor());
		indicator->setDestinationPos(vec3(packetReciver->getX(), 0, packetReciver->getZ()));
		drone->setHasPacket(true);
	}
}

void Tema2::checkGatePass() {
    if (currentGate < gates.size() && gates[currentGate]->checkIfPassed(droneCamera->position)) {
        gates[currentGate]->setPassed();
        currentGate++;
        if (currentGate < gates.size()) {
            gates[currentGate]->setBlocked();
            generatePacket();
            indicator->setColor(packet->getColor());
			indicator->setDestinationPos(vec3(packet->getX(), 0, packet->getZ()));  
        }
    }
}

void Tema2::checkPacketRecive() {
	if (drone->getHasPacket() && packetReciver->checkRecived(camera->position, drone->getColiderRadius())) {
        packetReciver->recivePacket();
        drone->setHasPacket(false);
		if (currentGate < gates.size()) {
			gates[currentGate]->setActive();
			indicator->setColor(gates[currentGate]->getActiveColor());
            indicator->setDestinationPos(vec3(gates[currentGate]->getX(), 0, gates[currentGate]->getZ()));
            message->setMessage("Gate unlocked");
            message->setMinus(getXFrom1900(280, resolution.x), getYFrom980(70, resolution.y));
            message->startShowing();
		}
    }
}

void Tema2::generateObstacles() {
    float x_min, x_max, z_min, z_max;
	terrain->getCorners(x_min, x_max, z_min, z_max);
    int tries = 0;
    vector<Obstacle*> obstacleGates(gates.begin(), gates.end());
    vector<Obstacle*> obstacleBonuses(bonuses.begin(), bonuses.end());
    while (tries < 5 && obstacles.size() < obstacleCount / 2) {
		tries++;
        for (int i = 0; i < obstacleCount; i++) {
            // because rand gives maximum 32767, but i need 38000
            int firstRand = rand(), secondRand = rand(), thirdRand = rand(), fourthRand = rand();
            float x = (100.f * (x_min + 10) + (firstRand + secondRand) % ((int)(x_max - x_min - 20) * 100)) / 100;
            float z = (100.f * (z_min + 10) + (thirdRand + fourthRand) % ((int) (z_max - z_min - 20) * 100)) / 100;
            int gen = rand() % 10;
            float conflictRadius = 0.5;
            if (gen < 4) {
                conflictRadius = 17;
            } else {
                conflictRadius = 5;
            }
            if ((!packet->getExist() || !conflicts(x, z, conflictRadius, 2, packet->getX(), packet->getZ())) &&
                !conflicts(x, z, conflictRadius, 2, packetReciver->getX(), packetReciver->getZ()) && 
                !conflicts(x, z, conflictRadius, 1, droneCamera->position.x, droneCamera->position.z) &&
                !obstacleConflicts(obstacleGates, conflictRadius, x, z, 3) &&
                !obstacleConflicts(obstacleBonuses, conflictRadius, x, z, 3) &&
                !obstacleConflicts(obstacles, conflictRadius, x, z, 3)) {
                float scale = (150.f + rand() % 150) / 100;
                if (gen < 4) {
                    // float rotation = (0.f + rand() % 618) / 100;   because of collision detection...
					bool rotation = rand() % 2;
                    float colorAccent = (300.f + rand() % 200) / 1000;
                    obstacles.push_back(new Building(glm::vec3(colorAccent, colorAccent, colorAccent), x, z, scale, rotation ? M_PI / 2 : 0));
                }
                else {
                    bool moreLeafs = rand() % 2;
                    float trunckRed = (300.f + rand() % 150) / 1000;
                    float leafsRed = (0.f + rand() % 200) / 1000;
                    float leafsGreen = (300.f + rand() % 250) / 1000;
                    float leafsBlue = (100.f + rand() % 150) / 1000;
                    obstacles.push_back(new Tree(glm::vec3(leafsRed, leafsGreen, leafsBlue), glm::vec3(trunckRed, 0.231, 0.031), x, z, scale, moreLeafs));
                }
            }
        }
    }
}

void Tema2::generateGates() {
	float x_min, x_max, z_min, z_max;
	terrain->getCorners(x_min, x_max, z_min, z_max);
    vector<Obstacle*> obstacleBonuses(bonuses.begin(), bonuses.end());
	while (gates.size() < gatesCount) {
        vector<Obstacle*> obstacleGates(gates.begin(), gates.end());
        // because rand gives maximum 32767, but i need 38000
        int firstRand = rand(), secondRand = rand(), thirdRand = rand(), fourthRand = rand();
        float x = (100.f * (x_min + 10) + (firstRand + secondRand) % ((int)(x_max - x_min - 20) * 100)) / 100;
        float z = (100.f * (z_min + 10) + (thirdRand + fourthRand) % ((int)(z_max - z_min - 20) * 100)) / 100;
		float y = (100.f * 2 + rand() % (18 * 100)) / 100;
        if ((!packet->getExist() || !conflicts(x, z, 5, 2, packet->getX(), packet->getZ())) && 
            !conflicts(x, z, 5, 2, packetReciver->getX(), packetReciver->getZ()) &&
            !conflicts(x, z, 5, 1, droneCamera->position.x, droneCamera->position.z) &&
            !obstacleConflicts(obstacleBonuses, 5, x, z, 3) &&
            !obstacleConflicts(obstacleGates, 5, x, z, 3) &&
            !obstacleConflicts(obstacles, 5, x, z, 3)) {
            bool rotate90 = rand() % 2;
			float scale = (100.f + rand() % 50) / 100;
			gates.push_back(new Gate(vec3(1, 1, 1), x, y, z, scale, rotate90));
        }
	}
	gates[0]->setBlocked();
}

void Tema2::generateBonuses() {
    float x_min, x_max, z_min, z_max;
    terrain->getCorners(x_min, x_max, z_min, z_max);
    vector<Obstacle*> obstacleGates(gates.begin(), gates.end());
    while (bonuses.size() < gatesCount) {
        vector<Obstacle*> obstacleBonuses(bonuses.begin(), bonuses.end());
        // because rand gives maximum 32767, but i need 38000
        int firstRand = rand(), secondRand = rand(), thirdRand = rand(), fourthRand = rand();
        float x = (100.f * (x_min + 10) + (firstRand + secondRand) % ((int)(x_max - x_min - 20) * 100)) / 100;
        float z = (100.f * (z_min + 10) + (thirdRand + fourthRand) % ((int)(z_max - z_min - 20) * 100)) / 100;
        float y = (100.f * 2 + rand() % (18 * 100)) / 100;
        float scale = (100.f + rand() % 200) / 100;
        if (!conflicts(x, z, 3.5, 2, packetReciver->getX(), packetReciver->getZ()) &&
            !conflicts(x, z, 3.5, 1, droneCamera->position.x, droneCamera->position.z) &&
            !obstacleConflicts(obstacleGates, 2, x, z, 3.5) &&
            !obstacleConflicts(obstacleBonuses, 2, x, z, 3.5) &&
            !obstacleConflicts(obstacles, 2, x, z, 3.5)) {
			Packet* bonus = new Packet(vec3(1, 1, 0), x, y, z, scale);
            bonus->setExist(true);
            bonuses.push_back(bonus);
        }
    }
}

void Tema2::generatePacket() {
	float x_min, x_max, z_min, z_max;
	terrain->getCorners(x_min, x_max, z_min, z_max);
	vector<Obstacle*> obstacleGates(gates.begin(), gates.end());
    int tries = 0;
	while (tries < 10) {
		tries++;
        // because rand gives maximum 32767, but i need 38000
        int firstRand = rand(), secondRand = rand(), thirdRand = rand(), fourthRand = rand();
        float x = (100.f * (x_min + 10) + (firstRand + secondRand) % ((int)(x_max - x_min - 20) * 100)) / 100;
        float z = (100.f * (z_min + 10) + (thirdRand + fourthRand) % ((int)(z_max - z_min - 20) * 100)) / 100;
        if (!conflicts(x, z, 2, 2, packetReciver->getX(), packetReciver->getZ()) &&
            !conflicts(x, z, 2, 1, droneCamera->position.x, droneCamera->position.z) &&
            !obstacleConflicts(obstacleGates, 2, x, z, 3) &&
            !obstacleConflicts(obstacles, 2, x, z, 3)) {
            packet->setXZ(x, z);
        }
	}
    packet->setExist(true);
	indicator->setDestinationPos(vec3(packet->getX(), 0, packet->getZ()));
}

void Tema2::detectCollisions() {
    vector<Obstacle*> obstacleGates(gates.begin(), gates.end());
    for (Obstacle* obstacle : obstacles) {
        obstacleCollision(obstacle);
    }
    for (Obstacle* obstacle : obstacleGates) {
		obstacleCollision(obstacle);
    }
	obstacleCollision(packetReciver);
}

void Tema2::obstacleCollision(Obstacle* obstacle) {
    vec3 cameraPosAfterCollision = obstacle->collisionSphere(droneCamera->position, drone->getColiderRadius());
    if (cameraPosAfterCollision != vec3(-1)) {
        droneCamera->position = cameraPosAfterCollision;
        drone->drawDrone(this, droneCamera, 0);
        if (drone->getLastCollision() == -1) {
            drone->collision();
            drone->setSpeed(-(drone->getSpeed() / 2));
        }
    }
}

void Tema2::detectProjectilesCollision() {
    vector<Projectile*> projectiles_to_remove;
    vector<Packet*> bonusesToRemove;
    for (Projectile* projectile : projectiles) {
        bool removed = false;
        if (!projectile->isActive()) {
			projectiles_to_remove.push_back(projectile);
			removed = true;
            break;
        }
        vector<Obstacle*> obstacleGates(gates.begin(), gates.end());
        vector<Obstacle*> obstacleBonuses(bonuses.begin(), bonuses.end());
        if (removed) {
            break;
        }
        for (Obstacle* obstacle : obstacles) {
			if (projectileCollision(projectile, obstacle)) {
				projectiles_to_remove.push_back(projectile);
				removed = true;
				break;
			}
        }
        if (removed) {
            break;
        }
        for (Obstacle* obstacle : obstacleGates) {
            if (projectileCollision(projectile, obstacle)) {
                projectiles_to_remove.push_back(projectile);
                removed = true;
                break;
            }
        }
        if (removed) {
            break;
        }
        for (Obstacle* obstacle : obstacleBonuses) {
            if (projectileCollision(projectile, obstacle)) {
                projectiles_to_remove.push_back(projectile);
				bonusesToRemove.push_back((Packet*) obstacle);
                removed = true;
                if (currentGate < gates.size()) {
                    timer->decreaseSeconds(20); // decrease passed seconds
                    message->setMessage("+ 20 seconds");
                    message->setMinus(getXFrom1900(260, resolution.x), getYFrom980(70, resolution.y));
                    message->startShowing();
                }
                break;
            }
        }
        if (projectileCollision(projectile, packetReciver)) {
            projectiles_to_remove.push_back(projectile);
            removed = true;
            break;
        }
    }

	for (Projectile* projectile : projectiles_to_remove) {
		projectiles.erase(std::remove(projectiles.begin(), projectiles.end(), projectile), projectiles.end());
		delete projectile;
	}
	for (Packet* bonus : bonusesToRemove) {
		bonuses.erase(std::remove(bonuses.begin(), bonuses.end(), bonus), bonuses.end());
		delete bonus;
	}
}

bool Tema2::projectileCollision(Projectile* projectile, Obstacle* obstacle) {
    return obstacle->collisionSphere(projectile->getPosition(), projectile->getColiderRadius()) != vec3(-1);
}

void Tema2::RenderMeshWithColor(Mesh* mesh, vec3& color, const glm::mat4& modelMatrix, mat4 projectionMatrix, Camera* camera, bool fog) {
    Shader* shader = shaders["UniformColor"];
    if (!mesh || !shader->program)
        return;

    // Render an object using the specified shader and the specified position
    shader->Use();
    glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(camera->GetViewMatrix()));
    glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
    glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));
    int location = glGetUniformLocation(shader->GetProgramID(), "Color");
    glUniform3fv(location, 1, glm::value_ptr(color));
    location = glGetUniformLocation(shader->GetProgramID(), "DronePosition");
    glUniform3fv(location, 1, glm::value_ptr(droneCamera->position));
    location = glGetUniformLocation(shader->GetProgramID(), "Fog");
    glUniform1i(location, fog ? 1 : 0);
    
    mesh->Render();
}

void Tema2::RenderMainMeshWithColor(Mesh* mesh, vec3& color, const glm::mat4& modelMatrix) {
	RenderMeshWithColor(mesh, color, modelMatrix, mainProjectionMatrix, camera);
}

void Tema2::RenderMinMapMeshWithColor(Mesh* mesh, vec3& color, const glm::mat4& modelMatrix) {
	RenderMeshWithColor(mesh, color, modelMatrix, minMapProjectionMatrix, minMapCamera);
}

void Tema2::RenderIndicatorMeshWithColor(Mesh* mesh, vec3& color, const glm::mat4& modelMatrix) {
	RenderMeshWithColor(mesh, color, modelMatrix, indicatorProjectionMatrix, indicatorCamera, false);
}

void Tema2::RenderMesh(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix)
{
    if (!mesh || !shader || !shader->program)
        return;

    // Render an object using the specified shader and the specified position
    shader->Use();
    glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(camera->GetViewMatrix()));
    glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(mainProjectionMatrix));
    glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));
    int location = glGetUniformLocation(shader->GetProgramID(), "DronePosition");
    glUniform3fv(location, 1, glm::value_ptr(droneCamera->position));
    location = glGetUniformLocation(shader->GetProgramID(), "ColorVariation");
    glUniform1i(location, 1);

    mesh->Render();
}

void Tema2::RenderMinMapMesh(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix)
{
    if (!mesh || !shader || !shader->program)
        return;

    // Render an object using the specified shader and the specified position
    shader->Use();
    glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(minMapCamera->GetViewMatrix()));
    glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(minMapProjectionMatrix));
    glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));

    mesh->Render();
}

void Tema2::OnInputUpdate(float deltaTime, int mods)
{
    if (pause) {
		return;
    }
    if (camera == droneCamera && !window->MouseHold(GLFW_MOUSE_BUTTON_RIGHT)) {
        drone->riseSpeed(-deltaTime);
    }
    if (camera == droneCamera && timer->isActive()) {
        if (window->MouseHold(GLFW_MOUSE_BUTTON_RIGHT))
        {
            if (drone->getLastCollision() == -1 || drone->getLastCollision() > drone->getStopTime()) {
                drone->riseSpeed(deltaTime);
            }
        }
        if (window->KeyHold(GLFW_KEY_W))
        {
            camera->RotateFirstPerson_OX(-deltaTime / 3 * M_PI);
        }
        if (window->KeyHold(GLFW_KEY_S))
        {
            camera->RotateFirstPerson_OX(deltaTime / 3 * M_PI);
        }
        if (window->KeyHold(GLFW_KEY_D))
        {
            camera->RotateFirstPerson_OY(-deltaTime / 3 * M_PI);
        }
        if (window->KeyHold(GLFW_KEY_A))
        {
            camera->RotateFirstPerson_OY(deltaTime / 3 * M_PI);
        }
        if (window->KeyHold(GLFW_KEY_Q))
        {
            camera->RotateFirstPerson_OZ(-deltaTime / 3 * M_PI);
        }
        if (window->KeyHold(GLFW_KEY_E))
        {
            camera->RotateFirstPerson_OZ(deltaTime / 3 * M_PI);
        }
    } else if (camera == cameraExplore) {
        if (window->MouseHold(GLFW_MOUSE_BUTTON_RIGHT)) {
            float cameraSpeed = 20.0;

            if (window->KeyHold(GLFW_KEY_W)) {
                cameraExplore->TranslateForward(cameraSpeed * deltaTime);
            }
            if (window->KeyHold(GLFW_KEY_A)) {
                cameraExplore->TranslateRight(-cameraSpeed * deltaTime);
            }

            if (window->KeyHold(GLFW_KEY_S)) {
                cameraExplore->TranslateForward(-cameraSpeed * deltaTime);
            }

            if (window->KeyHold(GLFW_KEY_D)) {
                cameraExplore->TranslateRight(cameraSpeed * deltaTime);
            }

            if (window->KeyHold(GLFW_KEY_Q)) {
                cameraExplore->TranslateUpward(cameraSpeed * deltaTime);
            }

            if (window->KeyHold(GLFW_KEY_E)) {
                cameraExplore->TranslateUpward(-cameraSpeed * deltaTime);
            }
        }
    }
}


void Tema2::OnKeyPress(int key, int mods)
{
	if (key == GLFW_KEY_F3) {
		camera->thirdCamera = !camera->thirdCamera;
        drone->setSeePacket(camera->thirdCamera);
	}
    if (key == GLFW_KEY_F1) {
        if (camera == droneCamera) {
            camera = cameraExplore;
            drone->setSpeed(0);
        } else if (camera == cameraExplore || camera == nullptr) {
            camera = droneCamera;
        }
    }
	if (key == GLFW_KEY_P) {
		pause = !pause;
	}
	if (key == GLFW_KEY_SPACE && timer->isActive()) {
        vec3 pos = droneCamera->position - vec3(1.4 * drone->getScale()) * droneCamera->up;
		projectiles.push_back(new Projectile(window->props.selfDir, projectileColor, pos.x, pos.y, pos.z,
            drone->getScale(), projectileSpeed, droneCamera->forward, projectileLife));
	}
	if (key == GLFW_KEY_O) { // restart, r is too close to control buttons...
        Clear();
        Init();
	}
}

void Tema2::OnKeyRelease(int key, int mods)
{
    // Add key release event
}


void Tema2::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
    // Add mouse move event
    if (camera == cameraExplore && window->MouseHold(GLFW_MOUSE_BUTTON_RIGHT) && !pause) {
        float sensivityOX = 0.001f;
        float sensivityOY = 0.001f;

        cameraExplore->RotateFirstPerson_OX(-sensivityOY * deltaY);
        cameraExplore->RotateFirstPerson_OY(-sensivityOX * deltaX);
    }
}


void Tema2::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button press event
    if (button == 1 && timer->isActive()) {
        vec3 pos = droneCamera->position - vec3(1.4 * drone->getScale()) * droneCamera->up;
        projectiles.push_back(new Projectile(window->props.selfDir, projectileColor, pos.x, pos.y, pos.z,
            drone->getScale(), projectileSpeed, droneCamera->forward, projectileLife));
    }
}


void Tema2::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button release event
}


void Tema2::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
}


void Tema2::OnWindowResize(int width, int height)
{
}
