#pragma once
#include "MotionTransform2D.h"

namespace OFX_MOTION_2D {
	// Slants the object. skew.x slants horizontally and skew.y slants vertically, in degrees.
	class Skew : public MotionTransform2D {
	private:
		glm::vec2 skewStart = glm::vec2(0, 0);
		glm::vec2 skewEnd = glm::vec2(0, 0);

	public:
		void update(const float currentTime) override {
			this->currentTime = currentTime;
			if (parameter.state == RUNNING) {
				float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
					parameter.state = DONE;
					});

				skew.x = ofxeasing::map_clamp(time, 0.0, parameter.durationTime, skewStart.x, skewEnd.x, parameter.easing);
				skew.y = ofxeasing::map_clamp(time, 0.0, parameter.durationTime, skewStart.y, skewEnd.y, parameter.easing);
			}
		}

		// distance : change in degrees from the current skew
		void startSkew(glm::vec2 distance, float duration, float delay, ofxeasing::function easing) override {
			startSkew(skew, skew + distance, duration, delay, easing);
		}

		void startSkew(glm::vec2 skewStart, glm::vec2 skewEnd, float duration, float delay, ofxeasing::function easing) override {
			this->skewStart = skewStart;
			this->skewEnd = skewEnd;
			parameter.startTime = currentTime + delay;
			parameter.durationTime = duration;
			parameter.easing = easing;
			parameter.state = RUNNING;
		}
	};
}
