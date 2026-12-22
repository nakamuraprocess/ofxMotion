#pragma once
#include "MotionColor.h"

// No color change. The state is DONE from the start, so it does not keep ofxMotion2D/3D alive.
class DefaultColor : public MotionColor {
public:
	DefaultColor() {
		parameter.state = DONE;
	}
};
