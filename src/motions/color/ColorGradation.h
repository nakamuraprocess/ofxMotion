#pragma once
#include "MotionColor.h"

// Changes the color from colorStart to colorEnd.
// setColorSpace(COLOR_SPACE_HSB) interpolates in HSB, so the middle stays vivid.

class ColorGradation : public MotionColor {
public:
	void update(const float currentTime) override {
		this->currentTime = currentTime;
		if (parameter.state == RUNNING) {
			float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
				parameter.state = DONE;
				});

			float t = ofxeasing::map_clamp(time, 0.0, parameter.durationTime, 0.0, 1.0, parameter.easing);
			color = lerpColor(colorStart, colorEnd, t);
		}
	}

	void startColorGradation(ofColor colorEnd, float duration, ofxeasing::function easing) override {
		this->colorEnd = colorEnd;
		colorStart = color;
		parameter.durationTime = duration;
		parameter.startTime = currentTime;
		parameter.easing = easing;
		parameter.state = RUNNING;
	}


	void startColorGradation(ofColor colorStart, ofColor colorEnd, float duration, ofxeasing::function easing) override {
		this->colorStart = colorStart;
		this->colorEnd = colorEnd;
		parameter.durationTime = duration;
		parameter.startTime = currentTime;
		parameter.easing = easing;
		parameter.state = RUNNING;
	}
};
