#pragma once
#include "MotionColor.h"

class DefaultColor : public MotionColor {
	DefaultColor() {
		parameter.state = DONE;
	}
};
