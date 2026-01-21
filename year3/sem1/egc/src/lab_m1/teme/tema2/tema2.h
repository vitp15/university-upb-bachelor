#pragma once

#include "components/simple_scene.h"
#include "components/text_renderer.h"
#include "lab_m1/teme/tema2/utils/camera.h"
#include "lab_m1/teme/tema2/utils/utils.h"
#include "lab_m1/teme/tema2/utils/transform3D.h"
#include "lab_m1/teme/tema2/utils/headers/Terrain.h"
#include "lab_m1/teme/tema2/utils/headers/Drone.h"
#include "lab_m1/teme/tema2/utils/headers/Obstacle.h"
#include "lab_m1/teme/tema2/utils/headers/Gate.h"
#include "lab_m1/teme/tema2/utils/headers/Packet.h"
#include "lab_m1/teme/tema2/utils/headers/Indicator.h"
#include "lab_m1/teme/tema2/utils/headers/Timer.h"
#include "lab_m1/teme/tema2/utils/headers/Message.h"
#include "lab_m1/teme/tema2/utils/headers/Projectile.h"

using namespace std;
using namespace glm;
using namespace tema2;

namespace m1
{
    struct ViewportArea
    {
        ViewportArea() : x(0), y(0), width(1), height(1) {}
        ViewportArea(int x, int y, int width, int height)
            : x(x), y(y), width(width), height(height) {}
        int x;
        int y;
        int width;
        int height;
    };

    class Tema2 : public gfxc::SimpleScene {
    public:
        Tema2();
        ~Tema2();

        void Init() override;
        void RenderMainMeshWithColor(Mesh* mesh, vec3& color, const glm::mat4& modelMatrix);
        void RenderMinMapMeshWithColor(Mesh* mesh, vec3& color, const glm::mat4& modelMatrix);
        void RenderIndicatorMeshWithColor(Mesh* mesh, vec3& color, const glm::mat4& modelMatrix);

    private:
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;

        void RenderMesh(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix) override;
        void Tema2::RenderMinMapMesh(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix);

        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnKeyRelease(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
        void OnWindowResize(int width, int height) override;

        void RenderMeshWithColor(Mesh* mesh, vec3& color, const glm::mat4& modelMatrix, mat4 projectionMatrix, Camera* camera, bool fog = true);
		void generateObstacles();
        void generateGates();
        void generateBonuses();
		void detectCollisions();
		void detectProjectilesCollision();
		bool projectileCollision(Projectile* projectile, Obstacle* obstacle);
        void obstacleCollision(Obstacle* obstacle);
        void checkPacketCollision();
        void checkGatePass();
		void checkPacketRecive();
		void generatePacket();
		void RenderMainScene(float deltaTimeSeconds);
        void RenderMinMap(float deltaTimeSeconds);
        void FrameEnd(Camera* camera, mat4 projectionMatrix);
        void FrameStart(ViewportArea viewportArea);
		void FrameStart(ViewportArea viewportArea, vec4 backgroundColor);
		void RenderIndicator(float deltaTimeSeconds);
        void RenderTimer();
        void RenderGameStatus();
        void RenderMessage();
        void RenderPause();
        void Clear();

        Camera *camera, *cameraExplore, *droneCamera, *minMapCamera, *indicatorCamera;
        Drone* drone;
		tema2::Terrain* terrain;
        mat4 mainProjectionMatrix, minMapProjectionMatrix, indicatorProjectionMatrix;
        ivec2 resolution;
		int obstacleCount, gatesCount, currentGate;
		vector<Obstacle*> obstacles;
        vector<Gate*> gates;
        vector<Packet*> bonuses;
		vector<Projectile*> projectiles;
        float projectileLife, projectileSpeed;
		vec3 projectileColor;
		Packet* packet;
		PacketReciver* packetReciver;
		ViewportArea miniViewportArea, indicatorViewportArea;
		Indicator* indicator;
        gfxc::TextRenderer* textRenderer;
        gfxc::TextRenderer* textRenderer1;
        vec3 textColor;
		Timer* timer;
        Message* message;
        bool pause;
    };
}
