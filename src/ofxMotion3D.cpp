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
	motionTransform->setup(now, pos, pos, scale, width, height, width, height, 0.0);
	motionColor->setup(now, ofColor(0, 0), ofColor(0, 0));
}

void ofxMotion3D::update(const float currentTime) {
	motionTransform->update(currentTime);
	motionColor->update(currentTime);
}

glm::vec3 ofxMotion3D::getPos() {
	return motionTransform->getPos();
}

MotionTransform3D::MotionState ofxMotion3D::getStateMotionTransform() {
	return motionTransform->getState();
}

MotionColor::MotionState ofxMotion3D::getStateMotionColor() {
	return motionColor->getState();
}

MotionTransform3D* ofxMotion3D::getMotionTransform() {
	return motionTransform.get();
}

MotionColor* ofxMotion3D::getMotionColor() {
	return motionColor.get();
}

void ofxMotion3D::setStateMotionTransform(MotionTransform3D::MotionState state) {
	motionTransform->setState(state);
}

void ofxMotion3D::setPos(glm::vec3 pos) {
	motionTransform->setPos(pos);
}
