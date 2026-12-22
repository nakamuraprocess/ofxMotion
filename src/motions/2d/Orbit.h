#pragma once
#include "MotionTransform2D.h"

namespace OFX_MOTION_2D {
	// Revolves around any point, starting from the current position.
	// The radius is the distance between the current position and the center.
	// degrees : how far to revolve (360 = one turn, negative = counterclockwise)
	// bRotateWithOrbit : true also turns the object itself, like the Moon always facing the Earth
	class Orbit : public MotionTransform2D {
	private:
		glm::vec2 center = glm::vec2(0, 0);
		float radianStart = 0.0f;
		float radius = 0.0f;
		float sweepRadian = 0.0f;
		bool bRotateWithOrbit = false;

	public:
		void update(const float currentTime) override {
			this->currentTime = currentTime;
			if (parameter.state == RUNNING) {
				float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
					parameter.state = DONE;
					});

				float radian = ofxeasing::map_clamp(time, 0.0, parameter.durationTime, 0.0, sweepRadian, parameter.easing);
				pos = center + glm::vec2(cos(radianStart + radian), sin(radianStart + radian)) * radius;
				if (bRotateWithOrbit) {
					degrees = degreesStart + glm::degrees(radian);
				}
			}
		}

		void startOrbit(glm::vec2 center, float sweepDegrees, bool bRotateWithOrbit, float duration, float delay, ofxeasing::function easing) override {
			this->center = center;
			glm::vec2 offset = pos - center;
			radius = glm::length(offset);
			radianStart = atan2(offset.y, offset.x);
			sweepRadian = glm::radians(sweepDegrees);
			this->bRotateWithOrbit = bRotateWithOrbit;
			degreesStart = degrees;
			if (bRotateWithOrbit) bRotate = true;
			parameter.startTime = currentTime + delay;
			parameter.durationTime = duration;
			parameter.easing = easing;
			parameter.state = RUNNING;
		}
	};
}
