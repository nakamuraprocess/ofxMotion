#pragma once
#include "MotionTransform2D.h"

namespace OFX_MOTION_2D {
	// Flips the object over like a card, by changing the flip factor from 1 to -1 (or back).
	// bHorizontal : true flips left and right, false flips top and bottom.
	// Each call flips from the current state, so calling it again flips the object back.
	class Flip : public MotionTransform2D {
	private:
		glm::vec2 flipStart = glm::vec2(0, 0);
		glm::vec2 flipEnd = glm::vec2(0, 0);

	public:
		void update(const float currentTime) override {
			this->currentTime = currentTime;
			if (parameter.state == RUNNING) {
				float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
					parameter.state = DONE;
					});

				flip.x = ofxeasing::map_clamp(time, 0.0, parameter.durationTime, flipStart.x, flipEnd.x, parameter.easing);
				flip.y = ofxeasing::map_clamp(time, 0.0, parameter.durationTime, flipStart.y, flipEnd.y, parameter.easing);
			}
		}

		void startFlip(bool bHorizontal, float duration, float delay, ofxeasing::function easing) override {
			flipStart = flip;
			flipEnd = flip;
			if (bHorizontal) {
				flipEnd.x = -flip.x;
			}
			else {
				flipEnd.y = -flip.y;
			}
			parameter.startTime = currentTime + delay;
			parameter.durationTime = duration;
			parameter.easing = easing;
			parameter.state = RUNNING;
		}
	};
}
