#pragma once
#include "MotionTransform3D.h"

namespace OFX_MOTION_3D {
	// Bounces "count" times from the current position, and the bounces get lower until it stops.
	// height : direction and height of the first bounce (in screen coordinates, glm::vec3(0, -100, 0) is upward)
	class Bounce : public MotionTransform3D {
	private:
		glm::vec3 height = glm::vec3(0, -100, 0);
		glm::vec3 posBase = glm::vec3(0, 0, 0);
		int count = 3;

	public:
		void update(const float currentTime) override {
			this->currentTime = currentTime;
			if (parameter.state == RUNNING) {
				float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
					parameter.state = DONE;
					});

				float t = time / parameter.durationTime;
				float decay = 1.0f - t;
				pos = posBase + height * std::abs(std::sin(PI * count * t)) * decay * decay;
			}
		}

		void startBounce(glm::vec3 height, int count, float duration, float delay) override {
			if (count <= 0 || duration <= 0.0f) {
				return;
			}
			this->height = height;
			this->count = count;
			posBase = pos;
			startParameter(duration, delay, ofxeasing::linear::easeNone);
		}
	};
}
