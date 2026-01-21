#pragma once
#include "components/simple_scene.h"

using namespace std;

class Cloud {
public:
	Cloud(float x, float y, float start, float end, float traversal_time, float scale, glm::vec3 color);
	~Cloud();

	Mesh* getMesh();
	void update(float deltaTimeSeconds);
	float getX();
	float getY();
	float getScale();

private:
	float x, y;
	float start, end;
	float traversal_time;
	float resolution;
	float scale;
	Mesh* mesh;
	glm::vec3 color;

	void addCircle(vector<VertexFormat>& vertices, vector<unsigned int>& indices, float x, float y, float radius);
	void createMesh();
};
