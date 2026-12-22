#pragma once
#include "ofMain.h"
#include "ofxEasing.h"
#include "MotionBase.h"

class MotionColor : public MotionBase {
public:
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


protected:
	// color parameter
	ofColor color;
	ofColor colorInitial;
	ofColor colorStart;
	ofColor colorEnd;
};
