#pragma once
#include "MotionTransform3D.h"

namespace OFX_MOTION_3D {
	// Rotates around an axis (in world space) by the given degrees.
	// For a continuous spin, use a large duration and degrees with linear::easeNone
	// (e.g. 360 * 100 degrees in 100 seconds = one turn per second).
	class Spin : public MotionTransform3D {
	private:
		glm::vec3 axis = glm::vec3(0, 1, 0);
		float radians = 0.0f;
		glm::quat orientationStart = glm::quat(1, 0, 0, 0);

	public:
		void update(const float currentTime) override {
			this->currentTime = currentTime;
			if (parameter.state == RUNNING) {
				float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
					parameter.state = DONE;
					});

				orientation = glm::angleAxis(radians * easedProgress(time), axis) * orientationStart;
			}
		}

		void startSpin(glm::vec3 axis, float degrees, float duration, float delay, ofxeasing::function easing) override {
			if (glm::length(axis) == 0.0f) {
				return;
			}
			this->axis = glm::normalize(axis);
			radians = glm::radians(degrees);
			orientationStart = orientation;
			startParameter(duration, delay, easing);
		}
	};
}
