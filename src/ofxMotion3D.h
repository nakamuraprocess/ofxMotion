#pragma once
#include <memory>
#include "base/MotionTransform3D.h"
#include "base/MotionColor.h"

#include "color/DefaultColor.h"
#include "color/ColorGradation.h"
#include "color/FadeInFadeOut.h"

#include "3d/DefaultTransform.h"
#include "3d/MoveLiner.h"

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

	glm::vec3 getPos();
	MotionTransform3D::MotionState getStateMotionTransform();
	MotionColor::MotionState getStateMotionColor();
	MotionTransform3D* getMotionTransform();
	MotionColor* getMotionColor();
	
	void setStateMotionTransform(MotionTransform3D::MotionState state);
	void setPos(glm::vec3 pos);

private:
	std::unique_ptr<MotionTransform3D> motionTransform;
	std::unique_ptr<MotionColor> motionColor;
	MotionTransform3D::MotionState stateTransform;
	MotionColor::MotionState stateColor;
};
