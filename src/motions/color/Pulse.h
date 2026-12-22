#pragma once
#include "MotionColor.h"

// Goes back and forth between the current color and the pulse color, like breathing.
// frequency : number of round trips per second
// The easing shapes each round trip. When finished, the color returns to the color at the start.
class Pulse : public MotionColor {
private:
	ofColor colorPulse;
	ofColor colorBase;
	float frequency = 1.0f;

public:
	void update(const float currentTime) override {
		this->currentTime = currentTime;
		if (parameter.state == RUNNING) {
			float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
				parameter.state = DONE;
				});

			if (parameter.state == DONE) {
				color = colorBase;
				return;
			}
			// 0 -> 1 -> 0 once per cycle
			float wave = 0.5f - 0.5f * cos(TWO_PI * frequency * time);
			float t = ofxeasing::map_clamp(wave, 0.0, 1.0, 0.0, 1.0, parameter.easing);
			color = lerpColor(colorBase, colorPulse, t);
		}
	}

	void startPulse(ofColor colorPulse, float frequency, float duration, float delay, ofxeasing::function easing) override {
		this->colorPulse = colorPulse;
		this->frequency = frequency;
		colorBase = color;
		parameter.startTime = currentTime + delay;
		parameter.durationTime = duration;
		parameter.easing = easing;
		parameter.state = RUNNING;
	}
};
