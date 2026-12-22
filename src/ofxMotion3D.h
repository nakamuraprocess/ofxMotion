#pragma once
#include <memory>
#include "base/MotionTransform3D.h"
#include "base/MotionColor.h"

#include "color/DefaultColor.h"
#include "color/ColorGradation.h"
#include "color/FadeInFadeOut.h"
#include "color/Blink.h"
#include "color/Flash.h"
#include "color/Pulse.h"
#include "color/HueCycle.h"
#include "color/MultiGradation.h"
#include "color/Flicker.h"
#include "color/Brightness.h"
#include "color/Saturation.h"

#include "3d/DefaultTransform.h"
#include "3d/MoveLinear.h"

class ofxMotion3D {
public:
	// Takes ownership of the given motion (allocated with new)
	void setMotionTransformPtr(MotionTransform3D* ptr);
	void setMotionColorPtr(MotionColor* ptr);
	// Takes ownership of the given motion
	void setMotionTransform(std::unique_ptr<MotionTransform3D> ptr);
	void setMotionColor(std::unique_ptr<MotionColor> ptr);

	void setup(float now, glm::vec3 pos, glm::vec3 scale, float width, float height);
	void update(const float currentTime);

	// false when both the transform motion and the color motion are DONE. Updated in update().
	// Use it to remove finished instances from a container.
	// Once it becomes false, it stays false even if a motion is started again (until setup() is called again).
	// DefaultTransform and DefaultColor are DONE from the start, so they do not keep the instance alive.
	bool isAlive() const;

	glm::vec3 getPos() const;
	MotionBase::MotionState getStateMotionTransform() const;
	MotionBase::MotionState getStateMotionColor() const;
	MotionTransform3D* getMotionTransform() const;
	MotionColor* getMotionColor() const;

	void setStateMotionTransform(MotionBase::MotionState state);
	void setPos(glm::vec3 pos);

private:
	std::unique_ptr<MotionTransform3D> motionTransform;
	std::unique_ptr<MotionColor> motionColor;
	bool bStateAlive = true;

	void updateStateAlive();
};
