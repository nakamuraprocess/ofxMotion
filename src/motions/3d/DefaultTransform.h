#pragma once
#include "MotionTransform3D.h"

namespace OFX_MOTION_3D {
	// No motion. The state is DONE from the start, so it does not keep ofxMotion3D alive.
	class DefaultTransform : public MotionTransform3D {
	public:
		DefaultTransform() {
			parameter.state = DONE;
		}
	};
}
