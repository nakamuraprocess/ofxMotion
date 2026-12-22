#pragma once
#include "MotionTransform2D.h"

namespace OFX_MOTION_2D {
	// Moves toward the target with a spring (physics simulation).
	// It overshoots and settles depending on stiffness and damping, and becomes DONE when it stops.
	// Calling startSpring() again while running changes the target and keeps the current velocity,
	// so it can smoothly follow a moving target such as the mouse.
	//   stiffness 170, damping 26 : no overshoot
	//   stiffness 200, damping 10 : bouncy
	class Spring : public MotionTransform2D {
	private:
		glm::vec2 target = glm::vec2(0, 0);
		glm::vec2 velocity = glm::vec2(0, 0);
		float stiffness = 170.0f;
		float damping = 26.0f;
		float timeRecently = 0.0f;

	public:
		void update(const float currentTime) override {
			this->currentTime = currentTime;
			if (parameter.state == RUNNING) {
				float dt = ofClamp(currentTime - timeRecently, 0.0, 0.1);
				timeRecently = currentTime;
				if (currentTime < parameter.startTime) {
					return;
				}

				// Fixed small steps keep the simulation stable at any frame rate
				const float step = 1.0f / 240.0f;
				while (dt > 0.0f) {
					float h = std::min(step, dt);
					glm::vec2 acceleration = stiffness * (target - pos) - damping * velocity;
					velocity += acceleration * h;
					pos += velocity * h;
					dt -= h;
				}

				if (glm::length(target - pos) < 0.05f && glm::length(velocity) < 0.05f) {
					pos = target;
					velocity = glm::vec2(0, 0);
					parameter.state = DONE;
				}
			}
		}

		// target : position to move to (absolute coordinates)
		void startSpring(glm::vec2 target, float stiffness, float damping, float delay) override {
			this->target = target;
			this->stiffness = stiffness;
			this->damping = damping;
			if (parameter.state != RUNNING) {
				velocity = glm::vec2(0, 0);
				timeRecently = currentTime;
			}
			parameter.startTime = currentTime + delay;
			parameter.state = RUNNING;
		}
	};
}
