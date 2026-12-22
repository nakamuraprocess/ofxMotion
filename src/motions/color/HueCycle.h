#pragma once
#include "MotionColor.h"

// Rotates the hue like a rainbow, keeping the saturation and the brightness.
// turns : number of turns around the color wheel (negative turns the other way)
// Note: grey, black and white have no hue, so they do not change.
class HueCycle : public MotionColor {
private:
	float hueStart = 0.0f;
	float saturation = 0.0f;
	float brightness = 0.0f;
	float turns = 1.0f;

public:
	void update(const float currentTime) override {
		this->currentTime = currentTime;
		if (parameter.state == RUNNING) {
			float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
				parameter.state = DONE;
				});

			float t = ofxeasing::map_clamp(time, 0.0, parameter.durationTime, 0.0, 1.0, parameter.easing);
			float hue = fmod(hueStart + t * turns * 255.0f, 255.0f);
			if (hue < 0.0f) hue += 255.0f;
			color.setHsb(hue, saturation, brightness, color.a);
		}
	}

	void startHueCycle(float turns, float duration, float delay, ofxeasing::function easing) override {
		this->turns = turns;
		color.getHsb(hueStart, saturation, brightness);
		parameter.startTime = currentTime + delay;
		parameter.durationTime = duration;
		parameter.easing = easing;
		parameter.state = RUNNING;
	}
};
