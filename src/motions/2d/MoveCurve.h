#pragma once
#include "MotionTransform2D.h"

namespace OFX_MOTION_2D {
	class MoveCurve : public MotionTransform2D {
	private:
		float radius = 0.0f;
		float radian = 0.0;

	public:
		void update(const float currentTime) override {
			this->currentTime = currentTime;
			if (parameter.state == RUNNING) {
				float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
					parameter.state = DONE;
					});

				pos.x = ofxeasing::map_clamp(time, 0.0, parameter.durationTime, posStart.x, posEnd.x, parameter.easing);
				pos.y = ofxeasing::map_clamp(time, 0.0, parameter.durationTime, posStart.y, posEnd.y, parameter.easing);
				radian = ofxeasing::map_clamp(time, 0.0, parameter.durationTime, 0.0, PI, parameter.easing);

				// Bulge perpendicular to the direction of travel (the direction rotated by 90 degrees)
				glm::vec2 direction = glm::normalize(posEnd - posStart);
				glm::vec2 perpendicular(-direction.y, direction.x);
				float bulge = std::sin(radian) * radius;
				pos += bulge * perpendicular;
			}
		}

		void startMoveCurve(glm::vec2 distance, float radius, float duration, float delay, ofxeasing::function easing) override {
			posStart = pos;
			this->radius = radius;
			posEnd = pos + distance;
			parameter.startTime = currentTime + delay;
			parameter.durationTime = duration;
			parameter.easing = easing;
			parameter.state = RUNNING;
		}

		void startMoveCurve(glm::vec2 posStart, glm::vec2 posEnd, float radius, float duration, float delay, ofxeasing::function easing) override {
			this->posStart = posStart;
			this->posEnd = posEnd;
			this->radius = radius;
			parameter.startTime = currentTime + delay;
			parameter.durationTime = duration;
			parameter.easing = easing;
			parameter.state = RUNNING;
		}
	};
}
