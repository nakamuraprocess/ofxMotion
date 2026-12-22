#pragma once
#include "MotionTransform2D.h"

namespace OFX_MOTION_2D {
	class DefaultTransform : public MotionTransform2D {
		DefaultTransform() {
			parameter.state = DONE;
		}
	};
}
