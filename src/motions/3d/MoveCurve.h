#pragma once
#include "MotionTransform3D.h"

namespace OFX_MOTION_3D {
	// Moves from the start to the end while bulging out.
	// bulge : direction and size of the bulge at the middle of the way (e.g. glm::vec3(0, -200, 0) bulges upward by 200 px)
	class MoveCurve : public MotionTransform3D {
	private:
		glm::vec3 bulge = glm::vec3(0, 0, 0);

	public:
		void update(const float currentTime) override {
			this->currentTime = currentTime;
			if (parameter.state == RUNNING) {
				float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
					parameter.state = DONE;
					});

				float t = easedProgress(time);
				pos = posStart + (posEnd - posStart) * t + bulge * std::sin(PI * t);
			}
		}

		void startMoveCurve(glm::vec3 distance, glm::vec3 bulge, float duration, float delay, ofxeasing::function easing) override {
			startMoveCurve(pos, pos + distance, bulge, duration, delay, easing);
		}

		void startMoveCurve(glm::vec3 posStart, glm::vec3 posEnd, glm::vec3 bulge, float duration, float delay, ofxeasing::function easing) override {
			this->posStart = posStart;
			this->posEnd = posEnd;
			this->bulge = bulge;
			startParameter(duration, delay, easing);
		}
	};
}
