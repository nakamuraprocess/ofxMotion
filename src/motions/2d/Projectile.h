#pragma once
#include "MotionTransform2D.h"

namespace OFX_MOTION_2D {
	// Flies along a parabola with an initial velocity and gravity.
	// velocity is in px/s and gravity is in px/s^2 (e.g. glm::vec2(0, 980) pulls downward).
	// If bOrient is true, the object turns to face the direction of travel.
	class Projectile : public MotionTransform2D {
	private:
		glm::vec2 velocity = glm::vec2(0, 0);
		glm::vec2 gravity = glm::vec2(0, 0);
		bool bOrient = false;

	public:
		void update(const float currentTime) override {
			this->currentTime = currentTime;
			if (parameter.state == RUNNING) {
				float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
					parameter.state = DONE;
					});

				pos = posStart + velocity * time + 0.5f * gravity * time * time;
				if (bOrient) {
					glm::vec2 v = velocity + gravity * time;
					if (glm::length(v) > 0.0f) {
						degrees = degreesStart + glm::degrees(atan2(v.y, v.x));
					}
				}
			}
		}

		void startProjectile(glm::vec2 velocity, glm::vec2 gravity, bool bOrient, float duration, float delay) override {
			posStart = pos;
			degreesStart = degrees;
			this->velocity = velocity;
			this->gravity = gravity;
			this->bOrient = bOrient;
			if (bOrient) bRotate = true;
			parameter.startTime = currentTime + delay;
			parameter.durationTime = duration;
			parameter.state = RUNNING;
		}
	};
}
