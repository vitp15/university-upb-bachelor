#pragma once

#include "components/simple_scene.h"

using namespace glm;

namespace tema2 {
	class Timer {
	public:
		Timer(float maxTime);
		~Timer();
		void start();
		void addSeconds(float deltaTime);
		void decreaseSeconds(float deltaTIme);
		friend std::ostream& operator<<(std::ostream&, const Timer&);
		bool isActive();
		string toString();

	private:
		float maxTime;
		float currTime;
		bool active;
	};
}
