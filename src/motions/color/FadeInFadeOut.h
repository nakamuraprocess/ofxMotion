#pragma once
#include "MotionColor.h"

class FadeInFadeOut : public MotionColor {
private:
	float durationFadeIn = 0.0f;
	float durationHold = 0.0f;
	float durationFadeOut = 0.0f;

public:
	void update(const float currentTime) override {
		this->currentTime = currentTime;
		if (parameter.state == RUNNING) {
			float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
				parameter.state = DONE;
				});

			unsigned short a = 0;

			if (time < durationFadeIn) {
				a = ofxeasing::map_clamp(time, 0.0, durationFadeIn, colorStart.a, colorEnd.a, parameter.easing);
			}
			else if (time < durationFadeIn + durationHold) {
				a = colorEnd.a;
			}
			else if (time < durationFadeIn + durationHold + durationFadeOut) {
				a = ofxeasing::map_clamp(time, durationFadeIn + durationHold, durationFadeIn + durationHold + durationFadeOut, colorEnd.a, colorStart.a, parameter.easing);
			}
			
			color.set(color.r, color.g, color.b, a);
		}
	}

	void startFadeInFadeOut(int alphaStart, int alphaEnd, float durationFadeIn, float durationHold, float durationFadeOut, ofxeasing::function easing) override {
		parameter.durationTime = durationFadeIn + durationHold + durationFadeOut;
		parameter.startTime = currentTime;
		parameter.easing = easing;
		parameter.state = RUNNING;
		colorStart.a = alphaStart;
		colorEnd.a = alphaEnd;
		this->durationFadeIn = durationFadeIn;
		this->durationHold = durationHold;
		this->durationFadeOut = durationFadeOut;
	}

	void startFadeOutForce(int alphaEnd, float durationFadeOut, ofxeasing::function easing) override {
		parameter.durationTime = durationFadeOut;
		parameter.startTime = currentTime;
		parameter.easing = easing;
		parameter.state = RUNNING;
		colorStart.a = color.a;
		colorEnd.a = alphaEnd;
		// Fade from the current alpha to alphaEnd, using the fade-in part of update()
		this->durationFadeIn = durationFadeOut;
		durationHold = 0.0f;
		this->durationFadeOut = 0.0f;
	}
};
