#pragma once
#include "MotionTransform3D.h"

namespace OFX_MOTION_3D {
	// Moves in a straight line.
	class MoveLinear : public MotionTransform3D {
	public:
		void update(const float currentTime) override {
			this->currentTime = currentTime;
			if (parameter.state == RUNNING) {
				float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
					parameter.state = DONE;
					});

				pos = posStart + (posEnd - posStart) * easedProgress(time);
			}
		}

		void startMoveLinear(glm::vec3 distance, float duration, float delay, ofxeasing::function easing) override {
			startMoveLinear(pos, pos + distance, duration, delay, easing);
		}

		void startMoveLinear(glm::vec3 posStart, glm::vec3 posEnd, float duration, float delay, ofxeasing::function easing) override {
			this->posStart = posStart;
			this->posEnd = posEnd;
			startParameter(duration, delay, easing);
		}
	};
}
