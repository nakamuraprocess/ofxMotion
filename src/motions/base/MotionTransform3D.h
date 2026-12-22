#pragma once
#include "ofMain.h"
#include "ofxEasing.h"
#include "MotionBase.h"

class MotionTransform3D : public MotionBase {
public:
	// "now" is the current time of the app clock passed to update().
	// It lets start*() be called right after setup() without calling update() first.
	virtual void setup(float now, glm::vec3 pos, glm::vec3 posInitial, glm::vec3 scale, float width, float height, float widthInitial, float heightInitial) {
		this->currentTime = now;
		this->pos = pos;
		this->posInitial = posInitial;
		this->scale = scale;
		this->width = widthInitial * scale.x;
		this->height = heightInitial * scale.y;
		this->widthInitial = widthInitial;
		this->heightInitial = heightInitial;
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

	glm::vec3 getScale() const {
		return scale;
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

	void setPosStart(glm::vec3 pos) {
		posStart = pos;
	}

	void setPosEnd(glm::vec3 pos) {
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

	// MoveLinear
	virtual void startMoveLinear(glm::vec3 distance, float duration, float delay, ofxeasing::function easing) {}
	virtual void startMoveLinear(glm::vec3 posStart, glm::vec3 posEnd, float duration, float delay, ofxeasing::function easing) {}

protected:
	// translate parameter
	glm::vec3 pos = glm::vec3(0, 0, 0);
	glm::vec3 posInitial = glm::vec3(0, 0, 0);
	glm::vec3 posStart = glm::vec3(0, 0, 0);
	glm::vec3 posEnd = glm::vec3(0, 0, 0);

	// scale parameter
	float width = 0.0f;
	float height = 0.0f;
	float widthInitial = 0.0f;
	float heightInitial = 0.0f;
	glm::vec3 scale = glm::vec3(1, 1, 1);
};
