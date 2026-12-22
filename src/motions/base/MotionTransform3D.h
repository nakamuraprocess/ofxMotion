#pragma once
#include <vector>
#include "ofMain.h"
#include "ofxEasing.h"
#include "MotionBase.h"
#include <glm/gtc/quaternion.hpp>

// Base class of the 3D transform motions.
// The orientation is held as a quaternion, so rotations are interpolated smoothly without gimbal lock.
class MotionTransform3D : public MotionBase {
public:
	// What Oscillate moves back and forth
	enum OscillateTarget {
		OSCILLATE_POSITION,
		OSCILLATE_ROTATION,  // amplitude is Euler angles in degrees (x, y, z)
		OSCILLATE_SCALE
	};

	// "now" is the current time of the app clock passed to update().
	// It lets start*() be called right after setup() without calling update() first.
	virtual void setup(float now, glm::vec3 pos, glm::vec3 scale, glm::quat orientation) {
		this->currentTime = now;
		this->pos = posInitial = posStart = posEnd = pos;
		this->scale = scaleInitial = scale;
		this->orientation = orientationInitial = orientation;
	}

	virtual void update(const float currentTime) {}

	glm::vec3 getPos() const {
		return pos;
	}

	glm::vec3 getPosInitial() const {
		return posInitial;
	}

	glm::vec3 getPosStart() const {
		return posStart;
	}

	glm::vec3 getPosEnd() const {
		return posEnd;
	}

	glm::vec3 getScale() const {
		return scale;
	}

	glm::vec3 getScaleInitial() const {
		return scaleInitial;
	}

	glm::quat getOrientation() const {
		return orientation;
	}

	glm::quat getOrientationInitial() const {
		return orientationInitial;
	}

	// Local axis that Path (bOrient) and LookAt turn toward the target. Default: +X
	glm::vec3 getForwardAxis() const {
		return forwardAxis;
	}

	MotionState getState() const {
		return parameter.state;
	}

	const MotionParameter& getParameter() const {
		return parameter;
	}

	void setPos(glm::vec3 pos) {
		this->pos = pos;
	}

	void setScale(glm::vec3 scale) {
		this->scale = scale;
	}

	void setOrientation(glm::quat orientation) {
		this->orientation = orientation;
	}

	void setForwardAxis(glm::vec3 axis) {
		if (glm::length(axis) > 0.0f) {
			forwardAxis = glm::normalize(axis);
		}
	}

	void setState(MotionState state) {
		parameter.state = state;
	}

	void setParameter(MotionParameter parameter) {
		this->parameter = parameter;
	}

	// Moves back to the initial position
	void resetPos() {
		pos = posInitial;
	}

	// MoveLinear
	virtual void startMoveLinear(glm::vec3 distance, float duration, float delay, ofxeasing::function easing) {}
	virtual void startMoveLinear(glm::vec3 posStart, glm::vec3 posEnd, float duration, float delay, ofxeasing::function easing) {}

	// Spin
	virtual void startSpin(glm::vec3 axis, float degrees, float duration, float delay, ofxeasing::function easing) {}

	// Scale
	virtual void startScale(glm::vec3 scaleEnd, float duration, float delay, ofxeasing::function easing) {}
	virtual void startScale(glm::vec3 scaleStart, glm::vec3 scaleEnd, float duration, float delay, ofxeasing::function easing) {}

	// MoveCurve
	virtual void startMoveCurve(glm::vec3 distance, glm::vec3 bulge, float duration, float delay, ofxeasing::function easing) {}
	virtual void startMoveCurve(glm::vec3 posStart, glm::vec3 posEnd, glm::vec3 bulge, float duration, float delay, ofxeasing::function easing) {}

	// Orbit
	virtual void startOrbit(glm::vec3 center, glm::vec3 axis, float degrees, bool bRotateWithOrbit, float duration, float delay, ofxeasing::function easing) {}

	// Path
	virtual void startPath(const std::vector<glm::vec3>& points, bool bSmooth, bool bOrient, float duration, float delay, ofxeasing::function easing) {}

	// Oscillate
	virtual void startOscillate(OscillateTarget target, glm::vec3 amplitude, float frequency, float duration, float delay, ofxeasing::function easing) {}
	virtual void startOscillate(OscillateTarget target, glm::vec3 amplitudeStart, glm::vec3 amplitudeEnd, float frequency, float duration, float delay, ofxeasing::function easing) {}

	// SineWaveNoise
	virtual void startSineWaveNoise(glm::vec3 radius, float velocity, glm::vec3 center, float duration, float delay, ofxeasing::function easing) {}
	virtual void startSineWaveNoise(glm::vec3 radiusStart, glm::vec3 radiusEnd, float velocity, glm::vec3 center, float duration, float delay, ofxeasing::function easing) {}

	// Bounce
	virtual void startBounce(glm::vec3 height, int count, float duration, float delay) {}

	// Shake
	virtual void startShake(glm::vec3 amplitude, float frequency, float duration, float delay, ofxeasing::function easing) {}

	// Helix
	virtual void startHelix(glm::vec3 axis, float radius, float turns, float duration, float delay, ofxeasing::function easing) {}

	// LookAt
	virtual void startLookAt(glm::vec3 target, float duration, float delay, ofxeasing::function easing) {}

protected:
	// Sets the timing of the motion and makes it RUNNING
	void startParameter(float duration, float delay, ofxeasing::function easing) {
		parameter.startTime = currentTime + delay;
		parameter.durationTime = duration;
		parameter.easing = easing;
		parameter.state = RUNNING;
	}

	// Progress of the motion with the easing applied (0 at the start, 1 at the end; can go beyond with back etc.)
	float easedProgress(float time) const {
		return ofxeasing::map_clamp(time, 0.0, parameter.durationTime, 0.0, 1.0, parameter.easing);
	}

	// Rotation that turns the vector "from" to the vector "to"
	static glm::quat rotationBetween(glm::vec3 from, glm::vec3 to) {
		if (glm::length(from) == 0.0f || glm::length(to) == 0.0f) {
			return glm::quat(1, 0, 0, 0);
		}
		return glm::quat(glm::normalize(from), glm::normalize(to));
	}

	// translate parameter
	glm::vec3 pos = glm::vec3(0, 0, 0);
	glm::vec3 posInitial = glm::vec3(0, 0, 0);
	glm::vec3 posStart = glm::vec3(0, 0, 0);
	glm::vec3 posEnd = glm::vec3(0, 0, 0);

	// scale parameter
	glm::vec3 scale = glm::vec3(1, 1, 1);
	glm::vec3 scaleInitial = glm::vec3(1, 1, 1);

	// rotation parameter
	glm::quat orientation = glm::quat(1, 0, 0, 0);
	glm::quat orientationInitial = glm::quat(1, 0, 0, 0);
	glm::vec3 forwardAxis = glm::vec3(1, 0, 0);
};
