#pragma once
#include "MotionColor.h"

// Turns into the flash color at once, then goes back to the original color over the duration.
// Good for reactions such as hitting or pressing.
class Flash : public MotionColor {
private:
	ofColor colorFlash;
	ofColor colorBase;

public:
	void update(const float currentTime) override {
		this->currentTime = currentTime;
		if (parameter.state == RUNNING && currentTime >= parameter.startTime) {
			float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
				parameter.state = DONE;
				});

			float t = ofxeasing::map_clamp(time, 0.0, parameter.durationTime, 0.0, 1.0, parameter.easing);
			color = lerpColor(colorFlash, colorBase, t);
		}
	}

	void startFlash(ofColor colorFlash, float duration, float delay, ofxeasing::function easing) override {
		this->colorFlash = colorFlash;
		colorBase = color;
		parameter.startTime = currentTime + delay;
		parameter.durationTime = duration;
		parameter.easing = easing;
		parameter.state = RUNNING;
	}
};
