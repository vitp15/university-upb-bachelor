#pragma once
#include "components/simple_scene.h"

#define COMPLEXITY 3

using namespace std;

class Terrain {
public:
    Terrain(vector<float>& a, vector<float>& theta, int resolution, float scale, float y_min, float y_max);

    void setView(float view_x_min, float view_x_max, float view_y_min, float vie_y_max);
    void updateColor(glm::vec3 color);
    void updateMesh();
    float getScale();
    int getResolution();
    Mesh* getMesh();
	void getView(float& view_x_min, float& view_x_max, float& view_y_min, float& view_y_max);
	void getYScale(float& y_min, float& y_max);
	void getRealCoordinates(float relative_x, float& x, float& y);
	vector<float>* getYPos();
	bool checkCollision(float x, float y, float damage_radius, float tank_scale, float bullet_radius);
    void checkSlip(float deltaTime, float epsilon, float distance);

private:
    vector<float> a;
    vector<float> theta;
    int resolution;
    float scale;
    vector<float> y_pos;
	float y_min, y_max; // from  real sin function
    float view_x_min, view_x_max; // from the screen
    float view_y_min, view_y_max; // from the screen
    Mesh* mesh;
	glm::vec3 color;

    void generateYPos();
};
