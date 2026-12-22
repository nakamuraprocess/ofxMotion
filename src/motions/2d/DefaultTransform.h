#pragma once
#include "MotionTransform2D.h"

namespace OFX_MOTION_2D {
	// No motion. The state is DONE from the start, so it does not keep ofxMotion2D alive.
	class DefaultTransform : public MotionTransform2D {
	public:
		DefaultTransform() {
			parameter.state = DONE;
		}
	};
}
