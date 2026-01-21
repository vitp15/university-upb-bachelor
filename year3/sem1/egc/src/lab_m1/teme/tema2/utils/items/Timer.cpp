#include "lab_m1/teme/tema2/utils/headers/Timer.h"
#include <iomanip>

namespace tema2 {
	Timer::Timer(float maxTime)
		: maxTime(maxTime) {
		currTime = 0;
		active = false;
	}

	Timer::~Timer() {
	}

	void Timer::start() {
		active = true;
	}

	void Timer::addSeconds(float deltaTime) {
		currTime += deltaTime;
		if (currTime > maxTime) {
			currTime = maxTime;
			active = false;
		}
	}

	void Timer::decreaseSeconds(float deltaTime) {
		currTime -= deltaTime;
	}

	bool Timer::isActive() {
		return active;
	}

	std::ostream& operator<<(std::ostream& strm, const Timer& a) {
		return strm << std::setw(2) << std::setfill('0') << (int)(a.maxTime - a.currTime) / 60 << ":"
			<< std::setw(2) << std::setfill('0') << (int)(a.maxTime - a.currTime) % 60;
	}

	std::string Timer::toString() {
		std::stringstream ss;
		ss << *this;
		return ss.str();
	}
}
