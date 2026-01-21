#pragma once

#include "components/simple_scene.h"

namespace tema2 {
	class Terrain {
	public:
		Terrain(float x_min, float x_max, float z_min, float z_max, float x_resolution, float z_resolution);
		~Terrain();
		void getCorners(float& x_min, float& x_max, float& z_min, float& z_max);
		Mesh* getMesh();

	private:
		float x_min, x_max, z_min, z_max;
		float x_resolution, z_resolution;
		Mesh* mesh;
	};
}
