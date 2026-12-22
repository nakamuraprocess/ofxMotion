#pragma once
#include "MotionTransform2D.h"

namespace OFX_MOTION_2D {
	// Moves along a spiral: turns around the center while the radius changes.
	// radian : starting angle, turns : number of turns (negative turns counterclockwise)
	class Spiral : public MotionTransform2D {
	private:
		glm::vec2 center = glm::vec2(0, 0);
		float radianStart = 0.0f;
		float turns = 1.0f;
		glm::vec2 radiusStart = glm::vec2(0, 0);
		glm::vec2 radiusEnd = glm::vec2(0, 0);

	public:
		void update(const float currentTime) override {
			this->currentTime = currentTime;
			if (parameter.state == RUNNING) {
				float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
					parameter.state = DONE;
					});

				float t = ofxeasing::map_clamp(time, 0.0, parameter.durationTime, 0.0, 1.0, parameter.easing);
				float radian = radianStart + t * turns * TWO_PI;
				glm::vec2 radius = radiusStart + (radiusEnd - radiusStart) * t;
				pos = center + glm::vec2(cos(radian) * radius.x, sin(radian) * radius.y);
			}
		}

		// The current position is used as the center
		void startSpiral(float radian, float turns, glm::vec2 radiusStart, glm::vec2 radiusEnd, float duration, float delay, ofxeasing::function easing) override {
			startSpiral(pos, radian, turns, radiusStart, radiusEnd, duration, delay, easing);
		}

		void startSpiral(glm::vec2 center, float radian, float turns, glm::vec2 radiusStart, glm::vec2 radiusEnd, float duration, float delay, ofxeasing::function easing) override {
			this->center = center;
			radianStart = radian;
			this->turns = turns;
			this->radiusStart = radiusStart;
			this->radiusEnd = radiusEnd;
			parameter.startTime = currentTime + delay;
			parameter.durationTime = duration;
			parameter.easing = easing;
			parameter.state = RUNNING;
		}
	};
}
