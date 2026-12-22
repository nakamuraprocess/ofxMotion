#pragma once
#include "MotionTransform3D.h"

namespace OFX_MOTION_3D {
	// Moves back and forth along a sine wave (position, rotation or scale).
	// For rotation, the amplitude is Euler angles in degrees (x, y, z).
	// The amplitude can be eased from amplitudeStart to amplitudeEnd (e.g. to 0 for a damped swing).
	// When finished, the value returns to the value at the start.
	class Oscillate : public MotionTransform3D {
	private:
		OscillateTarget target = OSCILLATE_POSITION;
		glm::vec3 amplitudeStart = glm::vec3(0, 0, 0);
		glm::vec3 amplitudeEnd = glm::vec3(0, 0, 0);
		float frequency = 1.0f;
		glm::vec3 posBase = glm::vec3(0, 0, 0);
		glm::vec3 scaleBase = glm::vec3(1, 1, 1);
		glm::quat orientationBase = glm::quat(1, 0, 0, 0);

		void apply(glm::vec3 offset) {
			if (target == OSCILLATE_POSITION) {
				pos = posBase + offset;
			}
			else if (target == OSCILLATE_ROTATION) {
				orientation = glm::quat(glm::radians(offset)) * orientationBase;
			}
			else if (target == OSCILLATE_SCALE) {
				scale = scaleBase + offset;
			}
		}

	public:
		void update(const float currentTime) override {
			this->currentTime = currentTime;
			if (parameter.state == RUNNING) {
				float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
					parameter.state = DONE;
					});

				if (parameter.state == DONE) {
					apply(glm::vec3(0, 0, 0));
					return;
				}
				glm::vec3 amplitude = amplitudeStart + (amplitudeEnd - amplitudeStart) * easedProgress(time);
				apply(amplitude * std::sin(TWO_PI * frequency * time));
			}
		}

		// frequency : number of round trips per second
		void startOscillate(OscillateTarget target, glm::vec3 amplitude, float frequency, float duration, float delay, ofxeasing::function easing) override {
			startOscillate(target, amplitude, amplitude, frequency, duration, delay, easing);
		}

		void startOscillate(OscillateTarget target, glm::vec3 amplitudeStart, glm::vec3 amplitudeEnd, float frequency, float duration, float delay, ofxeasing::function easing) override {
			this->target = target;
			this->amplitudeStart = amplitudeStart;
			this->amplitudeEnd = amplitudeEnd;
			this->frequency = frequency;
			posBase = pos;
			scaleBase = scale;
			orientationBase = orientation;
			startParameter(duration, delay, easing);
		}
	};
}
