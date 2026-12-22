#pragma once
#include "ofMain.h"
#include "ofxEasing.h"
#include "MotionBase.h"
#include <vector>

class MotionColor : public MotionBase {
public:
	// Color space used to interpolate between two colors (ColorGradation, MultiGradation, Flash, Pulse)
	//   COLOR_SPACE_RGB : mixes the red, green and blue values (the middle can look dull)
	//   COLOR_SPACE_HSB : goes around the color wheel by the shortest way (the middle stays vivid)
	enum ColorSpace {
		COLOR_SPACE_RGB,
		COLOR_SPACE_HSB
	};

	// "now" is the current time of the app clock passed to update().
	virtual void setup(float now, ofColor color, ofColor colorInitial) {
		this->currentTime = now;
		this->colorStart = this->color = color;
		this->colorInitial = colorInitial;
	}

	virtual void update(const float currentTime) {}

	ofColor getColor() const {
		return color;
	}

	ofColor getColorInitial() const {
		return colorInitial;
	}

	ofColor getColorStart() const {
		return colorStart;
	}

	ofColor getColorEnd() const {
		return colorEnd;
	}

	MotionState getState() const {
		return parameter.state;
	}

	const MotionParameter& getParameter() const {
		return parameter;
	}

	void setColor(ofColor color) {
		this->color = color;
	}

	void setColorStart(ofColor color) {
		colorStart = color;
	}

	void setColorEnd(ofColor color) {
		colorEnd = color;
	}

	void setState(MotionState state) {
		parameter.state = state;
	}

	void setParameter(MotionParameter parameter) {
		this->parameter = parameter;
	}

	void setColorSpace(ColorSpace colorSpace) {
		this->colorSpace = colorSpace;
	}

	ColorSpace getColorSpace() const {
		return colorSpace;
	}

	virtual void reset() {
		color = colorStart;
		parameter.state = IDLING;
	}

	// ColorGradation
	virtual void startColorGradation(ofColor colorEnd, float duration, ofxeasing::function easing) {}
	virtual void startColorGradation(ofColor colorStart, ofColor colorEnd, float duration, ofxeasing::function easing) {}

	// FadeInFadeOut
	virtual void startFadeInFadeOut(int alphaStart, int alphaEnd, float durationFadeIn, float durationHold, float durationFadeOut, ofxeasing::function easing) {}
	virtual void startFadeOutForce(int alphaEnd, float durationFadeOut, ofxeasing::function easing) {}

	// Blink
	virtual void startBlink(int count, float duration, float delay) {}
	virtual void startBlink(ofColor colorBlink, int count, float duration, float delay) {}

	// Flash
	virtual void startFlash(ofColor colorFlash, float duration, float delay, ofxeasing::function easing) {}

	// Pulse
	virtual void startPulse(ofColor colorPulse, float frequency, float duration, float delay, ofxeasing::function easing) {}

	// HueCycle
	virtual void startHueCycle(float turns, float duration, float delay, ofxeasing::function easing) {}

	// MultiGradation
	virtual void startMultiGradation(const std::vector<ofColor>& colors, float duration, float delay, ofxeasing::function easing) {}

	// Flicker
	virtual void startFlicker(float amount, float frequency, bool bAlpha, float duration, float delay) {}

	// Brightness
	virtual void startBrightness(float brightnessEnd, float duration, float delay, ofxeasing::function easing) {}
	virtual void startBrightness(float brightnessStart, float brightnessEnd, float duration, float delay, ofxeasing::function easing) {}

	// Saturation
	virtual void startSaturation(float saturationEnd, float duration, float delay, ofxeasing::function easing) {}
	virtual void startSaturation(float saturationStart, float saturationEnd, float duration, float delay, ofxeasing::function easing) {}


protected:
	// Interpolates between a and b (t = 0: a, t = 1: b) in the current color space.
	// t can go beyond 0 - 1 with easings such as back or elastic; the result is clamped.
	ofColor lerpColor(const ofColor& a, const ofColor& b, float t) const {
		auto mix = [t](float x, float y) {
			return ofClamp(x + (y - x) * t, 0.0, 255.0);
		};
		ofColor result;
		if (colorSpace == COLOR_SPACE_HSB) {
			float hueA, saturationA, brightnessA, hueB, saturationB, brightnessB;
			a.getHsb(hueA, saturationA, brightnessA);
			b.getHsb(hueB, saturationB, brightnessB);
			// Grey has no hue: use the hue of the other color
			if (saturationA == 0.0f) hueA = hueB;
			if (saturationB == 0.0f) hueB = hueA;
			// Shortest way around the color wheel (hue is 0 - 255)
			float hueDistance = hueB - hueA;
			if (hueDistance > 127.5f) hueDistance -= 255.0f;
			if (hueDistance < -127.5f) hueDistance += 255.0f;
			float hue = fmod(hueA + hueDistance * t, 255.0f);
			if (hue < 0.0f) hue += 255.0f;
			result.setHsb(hue, mix(saturationA, saturationB), mix(brightnessA, brightnessB), mix(a.a, b.a));
		}
		else {
			result.set(mix(a.r, b.r), mix(a.g, b.g), mix(a.b, b.b), mix(a.a, b.a));
		}
		return result;
	}

	ColorSpace colorSpace = COLOR_SPACE_RGB;

	// color parameter
	ofColor color;
	ofColor colorInitial;
	ofColor colorStart;
	ofColor colorEnd;
};
