#pragma once
#include "MotionTransform3D.h"

namespace OFX_MOTION_3D {
	// Wanders around the center with 3D noise, like something floating in the air.
	// radius   : how far it wanders from the center on each axis. It can be eased from radiusStart to radiusEnd.
	// velocity : how fast it wanders
	class SineWaveNoise : public MotionTransform3D {
	private:
		glm::vec3 radiusStart = glm::vec3(0, 0, 0);
		glm::vec3 radiusEnd = glm::vec3(0, 0, 0);
		glm::vec3 center = glm::vec3(0, 0, 0);
		glm::vec3 seed = glm::vec3(0, 0, 0);
		float velocity = 0.5f;
		float noiseCursor = 0.0f;
		float timeRecently = 0.0f;

	public:
		void update(const float currentTime) override {
			this->currentTime = currentTime;
			if (parameter.state == RUNNING) {
				float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
					parameter.state = DONE;
					});

				float timeDelta = ofClamp(currentTime - timeRecently, 0.0, 0.1);
				timeRecently = currentTime;
				noiseCursor += velocity * timeDelta;

				glm::vec3 radius = radiusStart + (radiusEnd - radiusStart) * easedProgress(time);
				glm::vec3 noise(ofSignedNoise(seed.x, noiseCursor), ofSignedNoise(seed.y, noiseCursor), ofSignedNoise(seed.z, noiseCursor));
				pos = center + noise * radius;
			}
		}

		void startSineWaveNoise(glm::vec3 radius, float velocity, glm::vec3 center, float duration, float delay, ofxeasing::function easing) override {
			startSineWaveNoise(radius, radius, velocity, center, duration, delay, easing);
		}

		void startSineWaveNoise(glm::vec3 radiusStart, glm::vec3 radiusEnd, float velocity, glm::vec3 center, float duration, float delay, ofxeasing::function easing) override {
			this->radiusStart = radiusStart;
			this->radiusEnd = radiusEnd;
			this->velocity = velocity;
			this->center = center;
			seed = glm::vec3(ofRandom(0, 1000), ofRandom(1000, 2000), ofRandom(2000, 3000));
			noiseCursor = 0.0f;
			timeRecently = currentTime;
			startParameter(duration, delay, easing);
		}
	};
}
