#pragma once
#include "MotionTransform2D.h"

namespace OFX_MOTION_2D {
	// Moves back and forth along a sine wave (position, rotation or scale), like a pendulum or a heartbeat.
	// The amplitude can be eased from amplitudeStart to amplitudeEnd (e.g. to 0 for a damped swing).
	// When finished, the value returns to the value at the start.
	class Oscillate : public MotionTransform2D {
	private:
		OscillateTarget target = OSCILLATE_POSITION;
		glm::vec2 amplitudeStart = glm::vec2(0, 0);
		glm::vec2 amplitudeEnd = glm::vec2(0, 0);
		float frequency = 1.0f;
		glm::vec2 posBase = glm::vec2(0, 0);
		glm::vec2 scaleBase = glm::vec2(1, 1);
		float degreesBase = 0.0f;

		void apply(glm::vec2 offset) {
			if (target == OSCILLATE_POSITION) {
				pos = posBase + offset;
			}
			else if (target == OSCILLATE_ROTATION) {
				degrees = degreesBase + offset.x;
			}
			else if (target == OSCILLATE_SCALE) {
				scale = scaleBase + offset;
				width = widthInitial * scale.x;
				height = heightInitial * scale.y;
			}
		}

	public:
		void update(const float currentTime) override {
			this->currentTime = currentTime;
			if (parameter.state == RUNNING) {
				float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
					parameter.state = DONE;
					});

				glm::vec2 amplitude;
				amplitude.x = ofxeasing::map_clamp(time, 0.0, parameter.durationTime, amplitudeStart.x, amplitudeEnd.x, parameter.easing);
				amplitude.y = ofxeasing::map_clamp(time, 0.0, parameter.durationTime, amplitudeStart.y, amplitudeEnd.y, parameter.easing);
				float wave = sin(TWO_PI * frequency * time);
				apply(parameter.state == DONE ? glm::vec2(0, 0) : amplitude * wave);
			}
		}

		// target    : what to oscillate (position in px, rotation in degrees (x only), or scale)
		// frequency : number of round trips per second
		void startOscillate(OscillateTarget target, glm::vec2 amplitude, float frequency, float duration, float delay, ofxeasing::function easing) override {
			startOscillate(target, amplitude, amplitude, frequency, duration, delay, easing);
		}

		void startOscillate(OscillateTarget target, glm::vec2 amplitudeStart, glm::vec2 amplitudeEnd, float frequency, float duration, float delay, ofxeasing::function easing) override {
			this->target = target;
			this->amplitudeStart = amplitudeStart;
			this->amplitudeEnd = amplitudeEnd;
			this->frequency = frequency;
			posBase = pos;
			scaleBase = scale;
			degreesBase = degrees;
			if (target == OSCILLATE_ROTATION) bRotate = true;
			parameter.startTime = currentTime + delay;
			parameter.durationTime = duration;
			parameter.easing = easing;
			parameter.state = RUNNING;
		}
	};
}
