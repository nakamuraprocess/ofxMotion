#pragma once
#include "MotionTransform2D.h"

namespace OFX_MOTION_2D {
	class Scale : public MotionTransform2D {
	public:
		void update(const float currentTime) override {
			this->currentTime = currentTime;
			if (parameter.state == RUNNING) {
				float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
					parameter.state = DONE;
					});

				scale.x = ofxeasing::map_clamp(time, 0.0, parameter.durationTime, scaleStart.x, scaleEnd.x, parameter.easing);
				scale.y = ofxeasing::map_clamp(time, 0.0, parameter.durationTime, scaleStart.y, scaleEnd.y, parameter.easing);

				width = widthInitial * scale.x;
				height = heightInitial * scale.y;
			}
		}

		void startScale(glm::vec2 scaleEnd, float duration, float delay, ofxeasing::function easing) override {
			scaleStart = scale;
			this->scaleEnd = scale + scaleEnd;
			parameter.durationTime = duration;
			parameter.startTime = currentTime + delay;
			parameter.easing = easing;
			parameter.state = RUNNING;
		}

		void startScale(glm::vec2 scaleStart, glm::vec2 scaleEnd, float duration, float delay, ofxeasing::function easing) override {
			this->scaleStart = scaleStart;
			this->scaleEnd = scaleEnd;
			parameter.durationTime = duration;
			parameter.startTime = currentTime + delay;
			parameter.easing = easing;
			parameter.state = RUNNING;
		}
	};
}
