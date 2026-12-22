#pragma once
#include "MotionTransform2D.h"

namespace OFX_MOTION_2D {
	// Bounces "count" times from the current position, and the bounces get lower until it stops.
	// height : direction and height of the first bounce (glm::vec2(0, -100) is upward)
	class Bounce : public MotionTransform2D {
	private:
		glm::vec2 height = glm::vec2(0, -100);
		glm::vec2 posBase = glm::vec2(0, 0);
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

		void startBounce(glm::vec2 height, int count, float duration, float delay) override {
			if (count <= 0 || duration <= 0.0f) {
				return;
			}
			this->height = height;
			this->count = count;
			posBase = pos;
			parameter.startTime = currentTime + delay;
			parameter.durationTime = duration;
			parameter.easing = ofxeasing::linear::easeNone;
			parameter.state = RUNNING;
		}
	};
}
