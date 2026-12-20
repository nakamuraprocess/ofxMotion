#pragma once
#include "MotionTransform2D.h"

namespace OFX_MOTION_2D {
	class SineWaveNoise : public MotionTransform2D {
	private:
		float timeRecently;
		glm::vec2 radiusStart;
		glm::vec2 radiusEnd;
		float velocity;
		glm::vec2 posOffset;
		glm::vec2 posNoiseCursor;

	public:
		void update(const float currentTime) {
			this->currentTime = currentTime;
			if (parameter.state == RUNNING) {
				float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
					parameter.state = DONE;
				});

				float timeDestination = currentTime - timeRecently;
				timeDestination = ofClamp(timeDestination, 0.0, 0.1);
				timeRecently = currentTime;

				// Ease the amplitude of the noise from radiusStart to radiusEnd
				glm::vec2 radius;
				radius.x = ofxeasing::map_clamp(time, 0.0, parameter.durationTime, radiusStart.x, radiusEnd.x, parameter.easing);
				radius.y = ofxeasing::map_clamp(time, 0.0, parameter.durationTime, radiusStart.y, radiusEnd.y, parameter.easing);

				posNoiseCursor += velocity * timeDestination;
				pos.x = ofSignedNoise(posNoiseCursor.x) * radius.x + posOffset.x;
				pos.y = ofSignedNoise(posNoiseCursor.y) * radius.y + posOffset.y;
			}
		}

		void startSineWaveNoise(glm::vec2 radius, float velocity, glm::vec2 posOffset, float duration, float delay, ofxeasing::function easing) {
			timeRecently = currentTime;
			posNoiseCursor = pos;
			radiusStart = radiusEnd = radius;
			this->velocity = velocity;
			this->posOffset = posOffset;
			parameter.startTime = currentTime + delay;
			parameter.durationTime = duration;
			parameter.state = RUNNING;
		}

		void startSineWaveNoise(glm::vec2 radiusStart, glm::vec2 radiusEnd, float velocity, glm::vec2 posOffset, float duration, float delay, ofxeasing::function easing) {
			timeRecently = currentTime;
			posNoiseCursor = pos;
			this->radiusStart = radiusStart;
			this->radiusEnd = radiusEnd;
			this->velocity = velocity;
			this->posOffset = posOffset;
			parameter.startTime = currentTime + delay;
			parameter.durationTime = duration;
			parameter.easing = easing;
			parameter.state = RUNNING;
		}
	};
}
