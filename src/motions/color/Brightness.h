#pragma once
#include "MotionColor.h"

// Changes only the brightness (0 - 255), keeping the hue and the saturation. 0 is black.
class Brightness : public MotionColor {
private:
	float brightnessStart = 0.0f;
	float brightnessEnd = 0.0f;

public:
	void update(const float currentTime) override {
		this->currentTime = currentTime;
		if (parameter.state == RUNNING) {
			float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
				parameter.state = DONE;
				});

			float value = ofxeasing::map_clamp(time, 0.0, parameter.durationTime, brightnessStart, brightnessEnd, parameter.easing);
			color.setBrightness(ofClamp(value, 0.0, 255.0));
		}
	}

	// From the current brightness
	void startBrightness(float brightnessEnd, float duration, float delay, ofxeasing::function easing) override {
		startBrightness(color.getBrightness(), brightnessEnd, duration, delay, easing);
	}

	void startBrightness(float brightnessStart, float brightnessEnd, float duration, float delay, ofxeasing::function easing) override {
		this->brightnessStart = brightnessStart;
		this->brightnessEnd = brightnessEnd;
		parameter.startTime = currentTime + delay;
		parameter.durationTime = duration;
		parameter.easing = easing;
		parameter.state = RUNNING;
	}
};
