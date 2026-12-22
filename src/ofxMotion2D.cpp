#include "ofxMotion2D.h"

void ofxMotion2D::setMotionTransformPtr(MotionTransform2D* ptr) {
	motionTransform.reset(ptr);
}

void ofxMotion2D::setMotionColorPtr(MotionColor* ptr) {
	motionColor.reset(ptr);
}

void ofxMotion2D::setMotionTransform(std::unique_ptr<MotionTransform2D> ptr) {
	motionTransform = std::move(ptr);
}

void ofxMotion2D::setMotionColor(std::unique_ptr<MotionColor> ptr) {
	motionColor = std::move(ptr);
}

void ofxMotion2D::setupCommon(float now, DrawMode drawMode, glm::vec2 pos, glm::vec2 scale, float width, float height, float degrees, ofColor color, AnchorMode anchor, int pointsInterpolatedMaxSize, bool bStateDisplay) {
	this->drawMode = drawMode;
	this->anchor = anchor;
	this->bStateDisplay = bStateDisplay;
	bStateAlive = true;
	setPointsInterpolatedSize(pointsInterpolatedMaxSize);
	motionTransform->setup(now, pos, pos, scale, width, height, width, height, degrees);
	motionColor->setup(now, color, color);
}

void ofxMotion2D::setup(float now, DrawMode drawMode, glm::vec2 pos, glm::vec2 scale, float width, float height, float degrees, ofColor color, AnchorMode anchor, int pointsInterpolatedMaxSize, bool bStateDisplay) {
	setupCommon(now, drawMode, pos, scale, width, height, degrees, color, anchor, pointsInterpolatedMaxSize, bStateDisplay);
}

void ofxMotion2D::setup(float now, DrawMode drawMode, ofImage* image, glm::vec2 pos, glm::vec2 scale, float width, float height, float degrees, AnchorMode anchor, int pointsInterpolatedMaxSize, bool bStateDisplay) {
	this->image = image;
	setupCommon(now, drawMode, pos, scale, width, height, degrees, ofColor(255), anchor, pointsInterpolatedMaxSize, bStateDisplay);
}

void ofxMotion2D::setup(float now, DrawMode drawMode, ofTexture* texture, glm::vec2 pos, glm::vec2 scale, float width, float height, float degrees, AnchorMode anchor, int pointsInterpolatedMaxSize, bool bStateDisplay) {
	this->texture = texture;
	setupCommon(now, drawMode, pos, scale, width, height, degrees, ofColor(255), anchor, pointsInterpolatedMaxSize, bStateDisplay);
}

void ofxMotion2D::setup(float now, DrawMode drawMode, ofTrueTypeFont* ttf, const std::string& strText, glm::vec2 pos, glm::vec2 scale, float degrees, ofColor color, AnchorMode anchor, int pointsInterpolatedMaxSize, bool bStateDisplay) {
	this->ttf = ttf;
	this->strText = strText;
	ofRectangle rectangle = ttf->getStringBoundingBox(strText, 0, 0);
	setupCommon(now, drawMode, pos, scale, rectangle.getWidth(), rectangle.getHeight(), degrees, color, anchor, pointsInterpolatedMaxSize, bStateDisplay);
}

void ofxMotion2D::setup(float now, glm::vec2 pos, glm::vec2 scale, float width, float height) {
	setupCommon(now, NONE, pos, scale, width, height, 0.0f, ofColor(0, 0), anchor, 0, false);
}

void ofxMotion2D::update(const float currentTime) {
	motionTransform->update(currentTime);
	motionColor->update(currentTime);
	updateStateAlive();
	updateInterpolatedPoints();
}

void ofxMotion2D::updateStateAlive() {
	// Once false, it stays false until setup() is called again
	bool bDoneTransform = (motionTransform == nullptr || motionTransform->getState() == MotionBase::DONE);
	bool bDoneColor = (motionColor == nullptr || motionColor->getState() == MotionBase::DONE);
	if (bDoneTransform && bDoneColor) {
		bStateAlive = false;
	}
}

bool ofxMotion2D::isAlive() const {
	return bStateAlive;
}

void ofxMotion2D::draw() {
	if (motionTransform->getState() == MotionBase::RUNNING || motionColor->getState() == MotionBase::RUNNING || bStateDisplay) {
		ofPushStyle();
		if ((drawMode == IMAGE || drawMode == TEXTURE || drawMode == FBO) && !bTint) {
			ofSetColor(255, motionColor->getColor().a);
		}
		else {
			ofSetColor(motionColor->getColor());
		}
		
		ofPushMatrix();

		// Skew and flip around the object's position (anchor point)
		glm::vec2 skew = motionTransform->getSkew();
		glm::vec2 flip = motionTransform->getFlip();
		if (skew != glm::vec2(0, 0) || flip != glm::vec2(1, 1)) {
			glm::mat4 shear(1.0f);
			shear[1][0] = tan(glm::radians(skew.x));
			shear[0][1] = tan(glm::radians(skew.y));
			ofTranslate(motionTransform->getPos());
			ofMultMatrix(shear);
			ofScale(flip.x, flip.y);
			ofTranslate(-motionTransform->getPos());
		}

		float x = motionTransform->getPos().x;
		float y = motionTransform->getPos().y;
		float drawRectangleX = getPoint(POINT_TOP_LEFT).x;
		float drawRectangleY = getPoint(POINT_TOP_LEFT).y;
		float width = motionTransform->getWidth();
		float height = motionTransform->getHeight();

		if (motionTransform->isRotate()) {
			if (drawMode == IMAGE || drawMode == TEXTURE || drawMode == FBO) {
				ofSetRectMode(OF_RECTMODE_CORNER);
			}
			else {
				ofSetRectMode(OF_RECTMODE_CENTER);
			}
			ofTranslate(motionTransform->getPos());
			ofRotateDeg(motionTransform->getDegrees());
			x = drawRectangleX = motionTransform->getAnchorPosForRotation();
			y = drawRectangleY = motionTransform->getAnchorPosForRotation();
		}

		if (drawMode == RECT) {
			ofDrawRectangle(drawRectangleX, drawRectangleY, width, height);
		}
		else if (drawMode == CIRCLE) {
			float radius = width * 0.25 + height * 0.25;
			glm::vec2 anchorPos = getAnchorPos(width * 0.5 + height * 0.5, width * 0.5 + height * 0.5);
			ofDrawCircle(x + radius - anchorPos.x, y + radius - anchorPos.y, radius);
		}
		else if (drawMode == TRIANGLE) {
			float triBase = width * 0.5;
			float triHeight = height;
			glm::vec2 anchorPos = getAnchorPos(width, height);
			ofDrawTriangle(x + triBase - anchorPos.x, y - anchorPos.y, x - anchorPos.x, y + triHeight - anchorPos.y, x + triBase * 2 - anchorPos.x, y + triHeight - anchorPos.y);
		}
		else if (drawMode == TEXT) {
			glm::vec2 anchorPos = getAnchorPos(width, height);
			ttf->drawString(strText, x - anchorPos.x, y + height - anchorPos.y);
		}
		else if (drawMode == TEXTURE) {
			glm::vec2 anchorPos = getAnchorPos(width, height);
			texture->setAnchorPoint(anchorPos.x, anchorPos.y);
			if (drawSubsection.bState) {
				texture->drawSubsection(x, y, drawSubsection.width, drawSubsection.height, drawSubsection.x, drawSubsection.y, drawSubsection.width, drawSubsection.height);
			}
			else {
				texture->draw(x, y, width, height);
			}
		}
		else if (drawMode == IMAGE) {
			glm::vec2 anchorPos = getAnchorPos(width, height);
			image->setAnchorPoint(anchorPos.x, anchorPos.y);
			if (drawSubsection.bState) {
				image->drawSubsection(x, y, drawSubsection.width, drawSubsection.height, drawSubsection.x, drawSubsection.y, drawSubsection.width, drawSubsection.height);
			}
			else {
				image->draw(x, y, width, height);
			}
		}
		else if (drawMode == FBO) {
			glm::vec2 anchorPos = getAnchorPos(width, height);
			fbo->setAnchorPoint(anchorPos.x, anchorPos.y);
			fbo->draw(x, y, width, height);
		}
		ofPopMatrix();
		ofPopStyle();
	}
}

glm::vec2 ofxMotion2D::getAnchorPos(float width, float height) const {
	glm::vec2 anchorPos = glm::vec2(0, 0);
	if (anchor == ANCHOR_CENTER) {
		anchorPos = glm::vec2(width * 0.5, height * 0.5);
	}
	else if (anchor == ANCHOR_BOTTOM_CENTER) {
		anchorPos = glm::vec2(width * 0.5, height);
	}
	else if (anchor == ANCHOR_BOTTOM_LEFT) {
		anchorPos = glm::vec2(0, height);
	}
	else if (anchor == ANCHOR_BOTTOM_RIGHT) {
		anchorPos = glm::vec2(width, height);
	}
	else if (anchor == ANCHOR_TOP_LEFT) {
		anchorPos = glm::vec2(0, 0);
	}
	else if (anchor == ANCHOR_TOP_RIGHT) {
		anchorPos = glm::vec2(width, 0);
	}
	return anchorPos;
}

glm::vec2 ofxMotion2D::getPos() const {
	return motionTransform->getPos();
}

glm::vec2 ofxMotion2D::getPoint(PointLocation pointLocation) const {
	float width = motionTransform->getWidth();
	float height = motionTransform->getHeight();
	glm::vec2 anchorPos = getAnchorPos(width, height);

	glm::vec2 point = glm::vec2(0, 0);
	if (pointLocation == POINT_TOP_LEFT) {
		point = motionTransform->getPos() - anchorPos;
	}
	else if (pointLocation == POINT_TOP_RIGHT) {
		point = motionTransform->getPos() - anchorPos + glm::vec2(width, 0);
	}
	else if (pointLocation == POINT_BOTTOM_LEFT) {
		point = motionTransform->getPos() - anchorPos + glm::vec2(0, height);
	}
	else if (pointLocation == POINT_BOTTOM_RIGHT) {
		point = motionTransform->getPos() - anchorPos + glm::vec2(width, height);
	}
	return point;
}

MotionBase::MotionState ofxMotion2D::getStateMotionTransform() const {
	return motionTransform->getState();
}

MotionBase::MotionState ofxMotion2D::getStateMotionColor() const {
	return motionColor->getState();
}

MotionTransform2D* ofxMotion2D::getMotionTransform() const {
	return motionTransform.get();
}

MotionColor* ofxMotion2D::getMotionColor() const {
	return motionColor.get();
}

const std::string& ofxMotion2D::getMotionName() const {
	return strMotionName;
}

const std::string& ofxMotion2D::getText() const {
	return strText;
}

const std::vector<glm::vec2>& ofxMotion2D::getPointsInterpolated() const {
	return pointsInterpolated;
}

void ofxMotion2D::setStateMotionTransform(MotionBase::MotionState state) {
	motionTransform->setState(state);
}

void ofxMotion2D::setPos(glm::vec2 pos) {
	motionTransform->setPos(pos);
}

void ofxMotion2D::setMirrorMode(bool vertical, bool horizontal) {
	image->mirror(vertical, horizontal);
}

void ofxMotion2D::setAnchorMode(AnchorMode anchor) {
	this->anchor = anchor;
}

void ofxMotion2D::setImage(ofImage* image) {
	this->image = image;
}

void ofxMotion2D::setDrawSubsection(float sx, float sy, float sw, float sh) {
	drawSubsection.bState = true;
	drawSubsection.x = sx;
	drawSubsection.y = sy;
	drawSubsection.width = sw;
	drawSubsection.height = sh;
	motionTransform->setWidthHeight(sw, sh);
}

bool ofxMotion2D::insideRect(int x, int y) const {
	return polyline.inside(x, y);
}

bool ofxMotion2D::insideCircle(int x, int y) const {
	if (!bStateInside) {
		return false;
	}
	float width = motionTransform->getWidth();
	float height = motionTransform->getHeight();
	float radius = width * 0.25 + height * 0.25;
	return radius > ofDist(motionTransform->getPos().x, motionTransform->getPos().y, x, y);
}

void ofxMotion2D::setStateInside(bool b) {
	bStateInside = b;
}

void ofxMotion2D::setStateDisplay(bool b) {
	bStateDisplay = b;
}

void ofxMotion2D::setTint(bool b) {
	bTint = b;
}

bool ofxMotion2D::isTint() const {
	return bTint;
}

void ofxMotion2D::setMotionName(const std::string name) {
	strMotionName = name;
}

void ofxMotion2D::updateInterpolatedPoints() {
	// Corners of the object rotated by the current angle around its position
	glm::vec2 center = getPos();
	float radianRotate = glm::radians(motionTransform->getDegrees());
	polyline.clear();
	for (int i = 0; i < POINT_MAX_SIZE; i++) {
		glm::vec2 offset = getPoint(PointLocation(i)) - center;
		float radian = atan2(offset.y, offset.x) + radianRotate;
		float radius = glm::length(offset);
		glm::vec2 rotated = center + glm::vec2(cos(radian), sin(radian)) * radius;
		polyline.addVertex(rotated.x, rotated.y);
		pointsInterpolated[i] = rotated;
	}
	polyline.close();

	// Additional points evenly spaced along the outline
	for (size_t i = POINT_MAX_SIZE; i < pointsInterpolated.size(); i++) {
		float percent = float(i) / (pointsInterpolated.size() - 1);
		pointsInterpolated[i] = polyline.getPointAtPercent(percent);
	}
}

void ofxMotion2D::setText(const std::string& text) {
	strText = text;
}

void ofxMotion2D::setPointsInterpolatedSize(int size) {
	int maxSize = size + (int)POINT_MAX_SIZE;
	pointsInterpolated.assign(maxSize, glm::vec2(0, 0));
}
