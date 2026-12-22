#pragma once
#include "ofMain.h"
#include "ofxEasing.h"

class MotionBase {
public:
	// Virtual destructor so derived motions are destroyed correctly via base pointers
	virtual ~MotionBase() = default;

	enum MotionState {
		IDLING = 0,
		RUNNING = 1,
		DONE = 2
	};

	struct MotionParameter {
		float startTime = 0.0f;
		float durationTime = 0.0f;
		MotionState state = IDLING;
		ofxeasing::function easing;
	};

	float timer(const float duration, const float currentTime, const float startTime, std::function<void()> const callback) {
		float time = currentTime - startTime;
		time = ofClamp(time, 0.0, duration);
		if (time == duration) {
			callback();
		}
		return time;
	};

protected:
	float currentTime = 0.0f;
	MotionParameter parameter;
};
