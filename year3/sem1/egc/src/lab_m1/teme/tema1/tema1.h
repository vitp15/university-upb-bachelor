#pragma once

#include "components/simple_scene.h"
#include "lab_m1/teme/tema1/utils/headers/Terrain.h"
#include "lab_m1/teme/tema1/utils/headers/Tank.h"
#include "lab_m1/teme/tema1/utils/headers/HealthBar.h"
#include "lab_m1/teme/tema1/utils/headers/Cloud.h"
#include "lab_m1/teme/tema1/utils/headers/AnimationIncrease.h"

namespace m1 {
	class Tema1 : public gfxc::SimpleScene {
    public:
        Tema1();
        ~Tema1();

        void Init() override;

    private:
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;

        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnKeyRelease(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
        void OnWindowResize(int width, int height) override;

        char RenderTank(Tank* tank, Tank* enemy, float deltaTimeSeconds); // return false if tank was destroyed
		void RestartGame();
		void RenderClouds(float deltaTimeSeconds);
        void RenderAnimations(float deltaTimeSeconds);

    protected:
        Terrain *terrain;
		Tank* tank1;
		Tank* tank2;
        float tank_scale_to_screen, gravity, power;
        float damage_radius;
        float epsilon;
        float allowed_distance;
        float bullet_damage, tank_health;
        float animation_duration;
        bool see_trajectory;
        glm::ivec2 resolution;
        vector<Cloud*> clouds;
        vector<AnimationIncrease*> animations;
	};
}
