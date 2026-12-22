#pragma once
#include "MotionTransform2D.h"

namespace OFX_MOTION_2D {
	// Shakes the position in small random steps, and the shaking fades out over the duration.
	// The easing controls how the shaking fades out. When finished, the position returns to the start.
	class Shake : public MotionTransform2D {
	private:
		glm::vec2 amplitude = glm::vec2(0, 0);
		float frequency = 20.0f;
		glm::vec2 posBase = glm::vec2(0, 0);
		float seed = 0.0f;

	public:
		void update(const float currentTime) override {
			this->currentTime = currentTime;
			if (parameter.state == RUNNING) {
				float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
					parameter.state = DONE;
					});

				if (parameter.state == DONE) {
					pos = posBase;
					return;
				}
				float envelope = ofxeasing::map_clamp(time, 0.0, parameter.durationTime, 1.0, 0.0, parameter.easing);
				float cursor = time * frequency;
				glm::vec2 noise(ofSignedNoise(seed, cursor), ofSignedNoise(seed + 100.0f, cursor));
				pos = posBase + noise * amplitude * envelope;
			}
		}

		// amplitude : maximum offset in px
		// frequency : how fast it shakes (higher is faster)
		void startShake(glm::vec2 amplitude, float frequency, float duration, float delay, ofxeasing::function easing) override {
			this->amplitude = amplitude;
			this->frequency = frequency;
			posBase = pos;
			seed = ofRandom(0, 1000);
			parameter.startTime = currentTime + delay;
			parameter.durationTime = duration;
			parameter.easing = easing;
			parameter.state = RUNNING;
		}
	};
}
