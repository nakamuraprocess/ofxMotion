#pragma once
#include "ofMain.h"
#include "ofxEasing.h"
#include "MotionBase.h"
#include <vector>

class MotionTransform2D : public MotionBase {
public:
	// What Oscillate moves back and forth
	enum OscillateTarget {
		OSCILLATE_POSITION,
		OSCILLATE_ROTATION,
		OSCILLATE_SCALE
	};

	// "now" is the current time of the app clock passed to update().
	// It lets start*() be called right after setup() without calling update() first.
	virtual void setup(float now, glm::vec2 pos, glm::vec2 posInitial, glm::vec2 scale, float width, float height, float widthInitial, float heightInitial, float degrees) {
		this->currentTime = now;
		this->pos = pos;
		this->posInitial = posInitial;
		this->scale = scale;
		this->width = widthInitial * scale.x;
		this->height = heightInitial * scale.y;
		this->widthInitial = widthInitial;
		this->heightInitial = heightInitial;
		this->degrees = degreesStart = degrees;
		if (degrees != 0.0f) this->bRotate = true;
	}

	virtual void update(const float currentTime) {}

	glm::vec2 getPos() const {
		return pos;
	}

	glm::vec2 getPosInitial() const {
		return posInitial;
	}

	glm::vec2 getPosStart() const {
		return posStart;
	}

	glm::vec2 getPosEnd() const {
		return posEnd;
	}

	float getWidth() const {
		return width;
	}

	float getHeight() const {
		return height;
	}

	float getWidthInitial() const {
		return widthInitial;
	}

	float getHeightInitial() const {
		return heightInitial;
	}

	glm::vec2 getScale() const {
		return scale;
	}

	bool isRotate() const {
		return bRotate;
	}

	float getDegrees() const {
		return degrees;
	}

	// Skew angles in degrees (x: horizontal, y: vertical)
	glm::vec2 getSkew() const {
		return skew;
	}

	// Flip factor: 1 is normal, -1 is flipped, 0 is edge-on
	glm::vec2 getFlip() const {
		return flip;
	}

	float getAnchorPosForRotation() const {
		return anchorPosForRotation;
	}

	MotionState getState() const {
		return parameter.state;
	}

	const MotionParameter& getParameter() const {
		return parameter;
	}

	void setPos(glm::vec2 pos) {
		this->pos = pos;
	}

	void setPosStart(glm::vec2 pos) {
		posStart = pos;
	}

	void setPosEnd(glm::vec2 pos) {
		posEnd = pos;
	}

	void setState(MotionState state) {
		parameter.state = state;
	}

	void setParameter(MotionParameter parameter) {
		this->parameter = parameter;
	}

	void setWidthHeight(float w, float h) {
		width = w;
		height = h;
	}

	// Moves back to the initial position
	void resetPos() {
		pos = posInitial;
	}


	// Bounce
	virtual void startBounce(glm::vec2 height, int count, float duration, float delay) {}

	// MoveCircle
	virtual void startMoveCircle(float radian, glm::vec2 radius, float duration, float delay, ofxeasing::function easing) {}
	virtual void startMoveCircle(glm::vec2 pos, float radian, glm::vec2 radius, float duration, float delay, ofxeasing::function easing) {}

	// MoveLinear
	virtual void startMoveLinear(glm::vec2 distance, float duration, float delay, ofxeasing::function easing) {}
	virtual void startMoveLinear(glm::vec2 posStart, glm::vec2 posEnd, float duration, float delay, ofxeasing::function easing) {}

	// MoveRadial
	virtual void startMoveRadial(float radian, glm::vec2 radiusEnd, float duration, float delay, ofxeasing::function easing) {}
	virtual void startMoveRadial(float radian, glm::vec2 radiusStart, glm::vec2 radiusEnd, float duration, float delay, ofxeasing::function easing) {}

	// MoveCurve
	virtual void startMoveCurve(glm::vec2 distance, float radius, float duration, float delay, ofxeasing::function easing) {}
	virtual void startMoveCurve(glm::vec2 posStart, glm::vec2 posEnd, float radius, float duration, float delay, ofxeasing::function easing) {}

	// SineWaveNoise
	virtual void startSineWaveNoise(glm::vec2 radius, float velocity, glm::vec2 posOffset, float duration, float delay, ofxeasing::function easing) {}
	virtual void startSineWaveNoise(glm::vec2 radiusStart, glm::vec2 radiusEnd, float velocity, glm::vec2 posOffset, float duration, float delay, ofxeasing::function easing) {}

	// Rotate
	virtual void startRotate(float degreesEnd, float anchorPosForRotation, float duration, ofxeasing::function easing) {}
	virtual void startRotate(float start, float target, float anchorPosForRotation, float duration, ofxeasing::function easing) {}

	// Scale
	virtual void startScale(glm::vec2 scaleEnd, float duration, float delay, ofxeasing::function easing) {}
	virtual void startScale(glm::vec2 start, glm::vec2 target, float duration, float delay, ofxeasing::function easing) {}

	// Oscillate
	virtual void startOscillate(OscillateTarget target, glm::vec2 amplitude, float frequency, float duration, float delay, ofxeasing::function easing) {}
	virtual void startOscillate(OscillateTarget target, glm::vec2 amplitudeStart, glm::vec2 amplitudeEnd, float frequency, float duration, float delay, ofxeasing::function easing) {}

	// Shake
	virtual void startShake(glm::vec2 amplitude, float frequency, float duration, float delay, ofxeasing::function easing) {}

	// Spring
	virtual void startSpring(glm::vec2 target, float stiffness, float damping, float delay) {}

	// Projectile
	virtual void startProjectile(glm::vec2 velocity, glm::vec2 gravity, bool bOrient, float duration, float delay) {}

	// Spiral
	virtual void startSpiral(float radian, float turns, glm::vec2 radiusStart, glm::vec2 radiusEnd, float duration, float delay, ofxeasing::function easing) {}
	virtual void startSpiral(glm::vec2 center, float radian, float turns, glm::vec2 radiusStart, glm::vec2 radiusEnd, float duration, float delay, ofxeasing::function easing) {}

	// Path
	virtual void startPath(const std::vector<glm::vec2>& points, bool bSmooth, bool bOrient, float duration, float delay, ofxeasing::function easing) {}

	// Orbit
	virtual void startOrbit(glm::vec2 center, float sweepDegrees, bool bRotateWithOrbit, float duration, float delay, ofxeasing::function easing) {}

	// Skew
	virtual void startSkew(glm::vec2 distance, float duration, float delay, ofxeasing::function easing) {}
	virtual void startSkew(glm::vec2 skewStart, glm::vec2 skewEnd, float duration, float delay, ofxeasing::function easing) {}

	// Flip
	virtual void startFlip(bool bHorizontal, float duration, float delay, ofxeasing::function easing) {}


protected:
	// translate parameter
	glm::vec2 pos = glm::vec2(0, 0);
	glm::vec2 posInitial = glm::vec2(0, 0);
	glm::vec2 posStart = glm::vec2(0, 0);
	glm::vec2 posEnd = glm::vec2(0, 0);

	// scale parameter
	float width = 0.0f;
	float height = 0.0f;
	float widthInitial = 0.0f;
	float heightInitial = 0.0f;
	glm::vec2 scale = glm::vec2(1, 1);
	glm::vec2 scaleStart = glm::vec2(1, 1);
	glm::vec2 scaleEnd = glm::vec2(1, 1);

	// rotate parameter
	bool bRotate = false;
	float degrees = 0.0f;
	float degreesStart = 0.0f;
	float degreesEnd = 0.0f;
	float anchorPosForRotation = 0.0f;

	// skew / flip parameter
	glm::vec2 skew = glm::vec2(0, 0);
	glm::vec2 flip = glm::vec2(1, 1);
};
