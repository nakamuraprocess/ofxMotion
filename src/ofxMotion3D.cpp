#include "ofxMotion3D.h"

void ofxMotion3D::setMotionTransformPtr(MotionTransform3D* ptr) {
	motionTransform.reset(ptr);
}

void ofxMotion3D::setMotionColorPtr(MotionColor* ptr) {
	motionColor.reset(ptr);
}

void ofxMotion3D::setMotionTransform(std::unique_ptr<MotionTransform3D> ptr) {
	motionTransform = std::move(ptr);
}

void ofxMotion3D::setMotionColor(std::unique_ptr<MotionColor> ptr) {
	motionColor = std::move(ptr);
}

void ofxMotion3D::setup(float now, glm::vec3 pos, glm::vec3 scale, float width, float height) {
	bStateAliveTransform = true;
	bStateAliveColor = true;
	motionTransform->setup(now, pos, pos, scale, width, height, width, height);
	motionColor->setup(now, ofColor(0, 0), ofColor(0, 0));
}

void ofxMotion3D::update(const float currentTime) {
	motionTransform->update(currentTime);
	motionColor->update(currentTime);
	bStateAliveTransform = motionTransform->getState() != MotionBase::DONE;
	bStateAliveColor = motionColor->getState() != MotionBase::DONE;
}

bool ofxMotion3D::isAlive() const {
	return bStateAliveTransform || bStateAliveColor;
}

bool ofxMotion3D::isAliveMotionTransform() const {
	return bStateAliveTransform;
}

bool ofxMotion3D::isAliveMotionColor() const {
	return bStateAliveColor;
}

glm::vec3 ofxMotion3D::getPos() const {
	return motionTransform->getPos();
}

MotionBase::MotionState ofxMotion3D::getStateMotionTransform() const {
	return motionTransform->getState();
}

MotionBase::MotionState ofxMotion3D::getStateMotionColor() const {
	return motionColor->getState();
}

MotionTransform3D* ofxMotion3D::getMotionTransform() const {
	return motionTransform.get();
}

MotionColor* ofxMotion3D::getMotionColor() const {
	return motionColor.get();
}

void ofxMotion3D::setStateMotionTransform(MotionBase::MotionState state) {
	motionTransform->setState(state);
}

void ofxMotion3D::setPos(glm::vec3 pos) {
	motionTransform->setPos(pos);
}
