#pragma once
#include "MotionTransform3D.h"

namespace OFX_MOTION_3D {
	// Shakes the position in small random steps on each axis, and the shaking fades out over the duration.
	// The easing controls how the shaking fades out. When finished, the position returns to the start.
	class Shake : public MotionTransform3D {
	private:
		glm::vec3 amplitude = glm::vec3(0, 0, 0);
		float frequency = 20.0f;
		glm::vec3 posBase = glm::vec3(0, 0, 0);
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
				float envelope = 1.0f - easedProgress(time);
				float cursor = time * frequency;
				glm::vec3 noise(ofSignedNoise(seed, cursor), ofSignedNoise(seed + 100.0f, cursor), ofSignedNoise(seed + 200.0f, cursor));
				pos = posBase + noise * amplitude * envelope;
			}
		}

		void startShake(glm::vec3 amplitude, float frequency, float duration, float delay, ofxeasing::function easing) override {
			this->amplitude = amplitude;
			this->frequency = frequency;
			posBase = pos;
			seed = ofRandom(0, 1000);
			startParameter(duration, delay, easing);
		}
	};
}
