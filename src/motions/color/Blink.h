#pragma once
#include "MotionColor.h"

// Switches between the current color and the blink color "count" times (no fading).
// Without colorBlink, it hides and shows (the blink color is the current color with alpha 0).
// It starts with the blink color, and returns to the color at the start when finished.
class Blink : public MotionColor {
private:
	ofColor colorBlink;
	ofColor colorBase;
	int count = 3;

public:
	void update(const float currentTime) override {
		this->currentTime = currentTime;
		if (parameter.state == RUNNING && currentTime >= parameter.startTime) {
			float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
				parameter.state = DONE;
				});

			if (parameter.state == DONE) {
				color = colorBase;
				return;
			}
			// First half of each blink: blink color, second half: original color
			float phase = time / parameter.durationTime * count;
			bool bBlink = (phase - floor(phase)) < 0.5f;
			color = bBlink ? colorBlink : colorBase;
		}
	}

	void startBlink(int count, float duration, float delay) override {
		ofColor hidden = color;
		hidden.a = 0;
		startBlink(hidden, count, duration, delay);
	}

	void startBlink(ofColor colorBlink, int count, float duration, float delay) override {
		if (count <= 0 || duration <= 0.0f) {
			return;
		}
		this->colorBlink = colorBlink;
		this->count = count;
		colorBase = color;
		parameter.startTime = currentTime + delay;
		parameter.durationTime = duration;
		parameter.state = RUNNING;
	}
};
