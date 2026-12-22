#pragma once
#include "MotionTransform3D.h"

namespace OFX_MOTION_3D {
	// Changes the scale of each axis (x, y, z).
	class Scale : public MotionTransform3D {
	private:
		glm::vec3 scaleStart = glm::vec3(1, 1, 1);
		glm::vec3 scaleEnd = glm::vec3(1, 1, 1);

	public:
		void update(const float currentTime) override {
			this->currentTime = currentTime;
			if (parameter.state == RUNNING) {
				float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
					parameter.state = DONE;
					});

				scale = scaleStart + (scaleEnd - scaleStart) * easedProgress(time);
			}
		}

		// From the current scale
		void startScale(glm::vec3 scaleEnd, float duration, float delay, ofxeasing::function easing) override {
			startScale(scale, scaleEnd, duration, delay, easing);
		}

		void startScale(glm::vec3 scaleStart, glm::vec3 scaleEnd, float duration, float delay, ofxeasing::function easing) override {
			this->scaleStart = scaleStart;
			this->scaleEnd = scaleEnd;
			startParameter(duration, delay, easing);
		}
	};
}
