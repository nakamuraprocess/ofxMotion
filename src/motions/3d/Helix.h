#pragma once
#include "MotionTransform3D.h"

namespace OFX_MOTION_3D {
	// Moves along a helix (like a spiral staircase or DNA), starting from the current position.
	// axis   : direction and length of the movement along the center line
	// radius : radius of the helix
	// turns  : number of turns (negative turns the other way)
	class Helix : public MotionTransform3D {
	private:
		glm::vec3 axis = glm::vec3(0, -100, 0);
		glm::vec3 center = glm::vec3(0, 0, 0);  // start of the center line
		glm::vec3 u = glm::vec3(1, 0, 0);       // from the center line to the start position
		glm::vec3 v = glm::vec3(0, 0, 1);       // perpendicular to u and the axis
		float radius = 0.0f;
		float turns = 1.0f;

	public:
		void update(const float currentTime) override {
			this->currentTime = currentTime;
			if (parameter.state == RUNNING) {
				float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
					parameter.state = DONE;
					});

				float t = easedProgress(time);
				float radian = TWO_PI * turns * t;
				pos = center + axis * t + (u * std::cos(radian) + v * std::sin(radian)) * radius;
			}
		}

		void startHelix(glm::vec3 axis, float radius, float turns, float duration, float delay, ofxeasing::function easing) override {
			if (glm::length(axis) == 0.0f) {
				return;
			}
			this->axis = axis;
			this->radius = radius;
			this->turns = turns;
			// Pick a direction perpendicular to the axis, and put the center line so that it starts at the current position
			glm::vec3 direction = glm::normalize(axis);
			glm::vec3 helper = std::abs(direction.y) < 0.99f ? glm::vec3(0, 1, 0) : glm::vec3(1, 0, 0);
			u = glm::normalize(glm::cross(helper, direction));
			v = glm::cross(direction, u);
			center = pos - u * radius;
			startParameter(duration, delay, easing);
		}
	};
}
