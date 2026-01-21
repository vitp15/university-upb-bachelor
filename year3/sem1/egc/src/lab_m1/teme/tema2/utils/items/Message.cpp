#include "lab_m1/teme/tema2/utils/headers/Message.h"

namespace tema2 {
	Message::Message(float animationTime) 
		: animationTime(animationTime), currTime(0), minusX(0), minusY(0) {
	}

	Message::~Message() {
	}

	void Message::setMessage(std::string message) {
		this->message = message;
	}

	void Message::setMinus(float minusX, float minusY) {
		this->minusX = minusX;
		this->minusY = minusY;
	}

	std::string Message::getMessage() {
		return message;
	}

	void Message::update(float deltaTimeSeconds) {
		if (!active) {
			return;
		}
		currTime += deltaTimeSeconds;
		if (currTime >= animationTime) {
			active = false;
			currTime = 0;
		}
	}

	bool Message::isActive() {
		return active;
	}

	void Message::startShowing() {
		active = true;
		currTime = 0;
	}

	float Message::getMinusX() {
		return minusX;
	}

	float Message::getMinusY() {
		return minusY;
	}
}
