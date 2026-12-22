#pragma once
#include "MotionTransform3D.h"

namespace OFX_MOTION_3D {
	// Revolves around a point on any axis, starting from the current position.
	// The radius is the distance between the current position and the center.
	// bRotateWithOrbit : true also turns the object itself, like the Moon always facing the Earth
	class Orbit : public MotionTransform3D {
	private:
		glm::vec3 center = glm::vec3(0, 0, 0);
		glm::vec3 axis = glm::vec3(0, 1, 0);
		glm::vec3 offsetStart = glm::vec3(0, 0, 0);
		float radians = 0.0f;
		bool bRotateWithOrbit = false;
		glm::quat orientationStart = glm::quat(1, 0, 0, 0);

	public:
		void update(const float currentTime) override {
			this->currentTime = currentTime;
			if (parameter.state == RUNNING) {
				float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
					parameter.state = DONE;
					});

				glm::quat rotation = glm::angleAxis(radians * easedProgress(time), axis);
				pos = center + rotation * offsetStart;
				if (bRotateWithOrbit) {
					orientation = rotation * orientationStart;
				}
			}
		}

		void startOrbit(glm::vec3 center, glm::vec3 axis, float degrees, bool bRotateWithOrbit, float duration, float delay, ofxeasing::function easing) override {
			if (glm::length(axis) == 0.0f) {
				return;
			}
			this->center = center;
			this->axis = glm::normalize(axis);
			offsetStart = pos - center;
			radians = glm::radians(degrees);
			this->bRotateWithOrbit = bRotateWithOrbit;
			orientationStart = orientation;
			startParameter(duration, delay, easing);
		}
	};
}
