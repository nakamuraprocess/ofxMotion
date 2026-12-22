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

void ofxMotion3D::setupCommon(float now, DrawMode drawMode, glm::vec3 pos, glm::vec3 size, ofColor color, glm::vec3 scale, glm::quat orientation, bool bStateDisplay) {
	this->drawMode = drawMode;
	this->size = size;
	this->bStateDisplay = bStateDisplay;
	bStateAlive = true;
	motionTransform->setup(now, pos, scale, orientation);
	motionColor->setup(now, color, color);
}

void ofxMotion3D::setup(float now, DrawMode drawMode, glm::vec3 pos, glm::vec3 size, ofColor color, glm::vec3 scale, glm::quat orientation, bool bStateDisplay) {
	setupCommon(now, drawMode, pos, size, color, scale, orientation, bStateDisplay);
}

void ofxMotion3D::setup(float now, ofMesh* mesh, glm::vec3 pos, ofColor color, glm::vec3 scale, glm::quat orientation, bool bStateDisplay) {
	this->mesh = mesh;
	setupCommon(now, MESH, pos, glm::vec3(1, 1, 1), color, scale, orientation, bStateDisplay);
}

void ofxMotion3D::update(const float currentTime) {
	motionTransform->update(currentTime);
	motionColor->update(currentTime);
	updateStateAlive();
}

void ofxMotion3D::draw() {
	if (drawMode == NONE) {
		return;
	}
	bool bRunning = motionTransform->getState() == MotionBase::RUNNING || motionColor->getState() == MotionBase::RUNNING;
	if (!bRunning && !bStateDisplay) {
		return;
	}

	ofPushStyle();
	ofSetColor(motionColor->getColor());
	if (bFill) {
		ofFill();
	}
	else {
		ofNoFill();
	}

	begin();
	if (drawMode == MESH) {
		if (mesh != nullptr) {
			if (bFill) {
				mesh->draw();
			}
			else {
				mesh->drawWireframe();
			}
		}
	}
	else {
		// Unit shapes scaled to the size, so every shape can have a different width, height and depth
		ofScale(size.x, size.y, size.z);
		switch (drawMode) {
		case BOX:
			ofDrawBox(0, 0, 0, 1, 1, 1);
			break;
		case SPHERE:
			ofSetSphereResolution(resolution);
			ofDrawSphere(0, 0, 0, 0.5f);
			break;
		case ICO_SPHERE:
			ofSetIcoSphereResolution(std::max(1, resolution / 12));
			ofDrawIcoSphere(0, 0, 0, 0.5f);
			break;
		case CONE:
			ofSetConeResolution(resolution, 1, 1);
			ofDrawCone(0, 0, 0, 0.5f, 1.0f);
			break;
		case CYLINDER:
			ofSetCylinderResolution(resolution, 1, 1);
			ofDrawCylinder(0, 0, 0, 0.5f, 1.0f);
			break;
		case PLANE:
			ofDrawPlane(0, 0, 0, 1, 1);
			break;
		default:
			break;
		}
	}
	end();

	ofPopStyle();
}

void ofxMotion3D::begin() {
	ofPushMatrix();
	ofMultMatrix(getTransformMatrix());
}

void ofxMotion3D::end() {
	ofPopMatrix();
}

void ofxMotion3D::updateStateAlive() {
	// Once false, it stays false until setup() is called again
	bool bDoneTransform = (motionTransform == nullptr || motionTransform->getState() == MotionBase::DONE);
	bool bDoneColor = (motionColor == nullptr || motionColor->getState() == MotionBase::DONE);
	if (bDoneTransform && bDoneColor) {
		bStateAlive = false;
	}
}

bool ofxMotion3D::isAlive() const {
	return bStateAlive;
}

glm::vec3 ofxMotion3D::getPos() const {
	return motionTransform->getPos();
}

glm::vec3 ofxMotion3D::getScale() const {
	return motionTransform->getScale();
}

glm::quat ofxMotion3D::getOrientation() const {
	return motionTransform->getOrientation();
}

glm::vec3 ofxMotion3D::getSize() const {
	return size;
}

ofxMotion3D::DrawMode ofxMotion3D::getDrawMode() const {
	return drawMode;
}

glm::mat4 ofxMotion3D::getTransformMatrix() const {
	glm::mat4 matrix = glm::translate(glm::mat4(1.0f), motionTransform->getPos());
	matrix = matrix * glm::mat4_cast(motionTransform->getOrientation());
	return glm::scale(matrix, motionTransform->getScale());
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

const std::string& ofxMotion3D::getMotionName() const {
	return strMotionName;
}

void ofxMotion3D::setStateMotionTransform(MotionBase::MotionState state) {
	motionTransform->setState(state);
}

void ofxMotion3D::setPos(glm::vec3 pos) {
	motionTransform->setPos(pos);
}

void ofxMotion3D::setSize(glm::vec3 size) {
	this->size = size;
}

void ofxMotion3D::setStateDisplay(bool b) {
	bStateDisplay = b;
}

void ofxMotion3D::setFill(bool b) {
	bFill = b;
}

void ofxMotion3D::setResolution(int resolution) {
	this->resolution = std::max(3, resolution);
}

void ofxMotion3D::setMotionName(const std::string name) {
	strMotionName = name;
}
