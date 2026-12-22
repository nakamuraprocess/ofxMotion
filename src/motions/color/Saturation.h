#pragma once
#include "MotionColor.h"

// Changes only the saturation (0 - 255), keeping the hue and the brightness. 0 is grey.
class Saturation : public MotionColor {
private:
	float saturationStart = 0.0f;
	float saturationEnd = 0.0f;

public:
	void update(const float currentTime) override {
		this->currentTime = currentTime;
		if (parameter.state == RUNNING) {
			float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
				parameter.state = DONE;
				});

			float value = ofxeasing::map_clamp(time, 0.0, parameter.durationTime, saturationStart, saturationEnd, parameter.easing);
			color.setSaturation(ofClamp(value, 0.0, 255.0));
		}
	}

	// From the current saturation
	void startSaturation(float saturationEnd, float duration, float delay, ofxeasing::function easing) override {
		startSaturation(color.getSaturation(), saturationEnd, duration, delay, easing);
	}

	void startSaturation(float saturationStart, float saturationEnd, float duration, float delay, ofxeasing::function easing) override {
		this->saturationStart = saturationStart;
		this->saturationEnd = saturationEnd;
		parameter.startTime = currentTime + delay;
		parameter.durationTime = duration;
		parameter.easing = easing;
		parameter.state = RUNNING;
	}
};
