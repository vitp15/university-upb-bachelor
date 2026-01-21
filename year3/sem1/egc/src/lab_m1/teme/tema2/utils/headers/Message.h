#pragma once

#include "components/simple_scene.h"

using namespace glm;

namespace tema2 {
	class Message {
	public:
		Message(float animationTime);
		~Message();

		void setMessage(std::string message);
		void setMinus(float minusX, float minusY);
		std::string getMessage();
		void update(float deltaTimeSeconds);
		bool isActive();
		void startShowing();
		float getMinusX();
		float getMinusY();

	private:
		std::string message;
		float animationTime;
		float currTime;
		float minusX, minusY;
		bool active;
	};
}
