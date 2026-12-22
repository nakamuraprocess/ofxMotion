#pragma once
#include <memory>
#include "base/MotionTransform3D.h"
#include "base/MotionColor.h"

#include "color/DefaultColor.h"
#include "color/ColorGradation.h"
#include "color/FadeInFadeOut.h"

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

	// Alive states, updated in update(). Use them to remove finished instances from a container.
	// A motion is alive until it becomes DONE (IDLING and RUNNING are alive),
	// and it becomes alive again when it is started again.
	//   isAlive()                : false when both the transform motion and the color motion are DONE
	//   isAliveMotionTransform() : false when the transform motion is DONE
	//   isAliveMotionColor()     : false when the color motion is DONE
	// Note: a motion that is never started (e.g. DefaultColor) stays IDLING and never becomes DONE,
	// so isAlive() stays true. In that case use the alive state of the motion you started.
	bool isAlive() const;
	bool isAliveMotionTransform() const;
	bool isAliveMotionColor() const;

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
	bool bStateAliveTransform = true;
	bool bStateAliveColor = true;
};
