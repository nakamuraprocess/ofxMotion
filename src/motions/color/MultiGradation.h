#pragma once
#include <vector>
#include "MotionColor.h"

// Changes through three or more colors in order. The duration is divided equally between the colors,
// and the easing is applied to each step. setColorSpace(COLOR_SPACE_HSB) interpolates in HSB.
class MultiGradation : public MotionColor {
private:
	std::vector<ofColor> colors;

public:
	void update(const float currentTime) override {
		this->currentTime = currentTime;
		if (parameter.state == RUNNING) {
			float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
				parameter.state = DONE;
				});

			size_t steps = colors.size() - 1;
			float stepDuration = parameter.durationTime / steps;
			size_t index = std::min((size_t)(time / stepDuration), steps - 1);
			float stepTime = time - stepDuration * index;
			float t = ofxeasing::map_clamp(stepTime, 0.0, stepDuration, 0.0, 1.0, parameter.easing);
			color = lerpColor(colors[index], colors[index + 1], t);
		}
	}

	// colors : at least 2 colors. Include the current color first to start from it.
	void startMultiGradation(const std::vector<ofColor>& colors, float duration, float delay, ofxeasing::function easing) override {
		if (colors.size() < 2 || duration <= 0.0f) {
			return;
		}
		this->colors = colors;
		parameter.startTime = currentTime + delay;
		parameter.durationTime = duration;
		parameter.easing = easing;
		parameter.state = RUNNING;
	}
};
