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
#include "3d/Spin.h"
#include "3d/Scale.h"
#include "3d/MoveCurve.h"
#include "3d/Orbit.h"
#include "3d/Path.h"
#include "3d/Oscillate.h"
#include "3d/SineWaveNoise.h"
#include "3d/Bounce.h"
#include "3d/Shake.h"
#include "3d/Helix.h"
#include "3d/LookAt.h"
#include "3d/Parallel.h"

class ofxMotion3D {
public:
	// Shapes are drawn with the default orientation of openFrameworks (ofDrawCone, ofDrawCylinder, ofDrawPlane, ...).
	enum DrawMode {
		BOX,
		SPHERE,
		ICO_SPHERE,
		CONE,
		CYLINDER,
		PLANE,
		MESH,      // draws the given ofMesh, scaled by "scale" (size is not used)
		NONE       // draws nothing (use begin() / end() to draw your own shapes)
	};

	// Takes ownership of the given motion (allocated with new)
	void setMotionTransformPtr(MotionTransform3D* ptr);
	void setMotionColorPtr(MotionColor* ptr);
	// Takes ownership of the given motion
	void setMotionTransform(std::unique_ptr<MotionTransform3D> ptr);
	void setMotionColor(std::unique_ptr<MotionColor> ptr);

	// size        : width, height and depth of the shape
	// scale       : scale animated by the motions (the drawn size is size * scale)
	// orientation : initial orientation (e.g. glm::quat(glm::radians(glm::vec3(30, 0, 0))))
	void setup(float now, DrawMode drawMode, glm::vec3 pos, glm::vec3 size, ofColor color,
		glm::vec3 scale = glm::vec3(1, 1, 1), glm::quat orientation = glm::quat(1, 0, 0, 0), bool bStateDisplay = false);
	void setup(float now, ofMesh* mesh, glm::vec3 pos, ofColor color,
		glm::vec3 scale = glm::vec3(1, 1, 1), glm::quat orientation = glm::quat(1, 0, 0, 0), bool bStateDisplay = false);
	void update(const float currentTime);

	// Draws the shape while a motion is RUNNING (or always with bStateDisplay)
	void draw();

	// Applies the position, orientation and scale of the motion, to draw your own shapes between them.
	// The size is not applied.
	void begin();
	void end();

	// false when both the transform motion and the color motion are DONE. Updated in update().
	// Use it to remove finished instances from a container.
	// Once it becomes false, it stays false even if a motion is started again (until setup() is called again).
	// DefaultTransform and DefaultColor are DONE from the start, so they do not keep the instance alive.
	bool isAlive() const;

	glm::vec3 getPos() const;
	glm::vec3 getScale() const;
	glm::quat getOrientation() const;
	glm::vec3 getSize() const;
	DrawMode getDrawMode() const;
	glm::mat4 getTransformMatrix() const;  // position * orientation * scale
	MotionBase::MotionState getStateMotionTransform() const;
	MotionBase::MotionState getStateMotionColor() const;
	MotionTransform3D* getMotionTransform() const;
	MotionColor* getMotionColor() const;
	const std::string & getMotionName() const;

	void setStateMotionTransform(MotionBase::MotionState state);
	void setPos(glm::vec3 pos);
	void setSize(glm::vec3 size);
	void setStateDisplay(bool b);
	// false draws the shape as a wireframe
	void setFill(bool b);
	void setResolution(int resolution);
	void setMotionName(const std::string name);

private:
	std::string strMotionName = "";
	std::unique_ptr<MotionTransform3D> motionTransform;
	std::unique_ptr<MotionColor> motionColor;
	DrawMode drawMode = NONE;
	ofMesh* mesh = nullptr;
	glm::vec3 size = glm::vec3(1, 1, 1);
	bool bStateAlive = true;
	bool bStateDisplay = false;
	bool bFill = true;
	int resolution = 24;

	void setupCommon(float now, DrawMode drawMode, glm::vec3 pos, glm::vec3 size, ofColor color, glm::vec3 scale, glm::quat orientation, bool bStateDisplay);
	void updateStateAlive();
};
