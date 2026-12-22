#pragma once
#include "MotionColor.h"

// Flickers irregularly with noise, like a candle or a broken neon light.
// amount    : how much it darkens (0.0 - 1.0)
// frequency : how fast it flickers (higher is faster)
// bAlpha    : true flickers the alpha (works for images too), false flickers the brightness
// When finished, the color returns to the color at the start.
class Flicker : public MotionColor {
private:
	ofColor colorBase;
	float amount = 0.5f;
	float frequency = 10.0f;
	bool bAlpha = false;
	float seed = 0.0f;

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
			float noise = ofNoise(seed, time * frequency);  // 0.0 - 1.0
			float level = 1.0f - amount * noise;
			color = colorBase;
			if (bAlpha) {
				color.a = colorBase.a * level;
			}
			else {
				color.r = colorBase.r * level;
				color.g = colorBase.g * level;
				color.b = colorBase.b * level;
			}
		}
	}

	void startFlicker(float amount, float frequency, bool bAlpha, float duration, float delay) override {
		this->amount = ofClamp(amount, 0.0, 1.0);
		this->frequency = frequency;
		this->bAlpha = bAlpha;
		colorBase = color;
		seed = ofRandom(0, 1000);
		parameter.startTime = currentTime + delay;
		parameter.durationTime = duration;
		parameter.state = RUNNING;
	}
};
