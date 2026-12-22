#pragma once
#include "MotionTransform3D.h"

namespace OFX_MOTION_3D {
	// Turns smoothly so that the forward axis (setForwardAxis(), default +X) points to the target.
	class LookAt : public MotionTransform3D {
	private:
		glm::quat orientationStart = glm::quat(1, 0, 0, 0);
		glm::quat orientationEnd = glm::quat(1, 0, 0, 0);

	public:
		void update(const float currentTime) override {
			this->currentTime = currentTime;
			if (parameter.state == RUNNING) {
				float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
					parameter.state = DONE;
					});

				orientation = glm::slerp(orientationStart, orientationEnd, easedProgress(time));
			}
		}

		void startLookAt(glm::vec3 target, float duration, float delay, ofxeasing::function easing) override {
			orientationStart = orientation;
			glm::vec3 forward = orientation * forwardAxis;
			orientationEnd = rotationBetween(forward, target - pos) * orientation;
			startParameter(duration, delay, easing);
		}
	};
}
