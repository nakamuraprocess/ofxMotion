#pragma once
#include <memory>
#include "base/MotionTransform2D.h"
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

#include "2d/DefaultTransform.h"
#include "2d/Bounce.h"
#include "2d/MoveCircle.h"
#include "2d/MoveLinear.h"
#include "2d/MoveCurve.h"
#include "2d/MoveRadial.h"
#include "2d/SineWaveNoise.h"
#include "2d/Rotate.h"
#include "2d/Scale.h"
#include "2d/Parallel.h"
#include "2d/Oscillate.h"
#include "2d/Shake.h"
#include "2d/Spring.h"
#include "2d/Projectile.h"
#include "2d/Spiral.h"
#include "2d/Path.h"
#include "2d/Orbit.h"
#include "2d/Skew.h"
#include "2d/Flip.h"

class ofxMotion2DBackground {
public:
	static void grid(float width, float height, float margin) {
		ofPushStyle();
		ofSetLineWidth(2);
		ofSetColor(150);
		for (int i = 1; i < (1000 / margin); i++) {
			ofDrawLine(0, (height * 0.5) - i * margin, width, (height * 0.5) - i * margin);
			ofDrawLine(0, (height * 0.5) + i * margin, width, (height * 0.5) + i * margin);
			ofDrawLine((width * 0.5) + i * margin, 0, (width * 0.5) + i * margin, height);
			ofDrawLine((width * 0.5) - i * margin, 0, (width * 0.5) - i * margin, height);
		}
		ofSetColor(0);
		ofDrawLine(width * 0.5, 0, width * 0.5, height);
		ofDrawLine(0, height * 0.5, width, height * 0.5);
		ofPopStyle();
	}

	static void greyGradient() {
		ofBackgroundGradient(ofColor(54, 54, 54), ofColor(198, 198, 198), OF_GRADIENT_LINEAR);
	}

	static void blueGradient() {
		ofBackgroundGradient(ofColor(0, 0, 54), ofColor(0, 0, 198), OF_GRADIENT_LINEAR);
	}
};


class ofxMotion2D {
public:
	enum DrawMode {
		RECT = 0,
		CIRCLE = 1,
		TRIANGLE = 2,
		IMAGE = 3,
		TEXTURE = 4,
		TEXT = 5,
		FBO = 6,
		NONE = 7
	};

	enum AnchorMode {
		ANCHOR_CENTER = 0,
		ANCHOR_BOTTOM_CENTER = 1,
		ANCHOR_TOP_LEFT = 2,
		ANCHOR_TOP_RIGHT = 3,
		ANCHOR_BOTTOM_LEFT = 4,
		ANCHOR_BOTTOM_RIGHT = 5,
	};

	enum PointLocation {
		POINT_TOP_LEFT = 0,
		POINT_TOP_RIGHT = 1,
		POINT_BOTTOM_RIGHT = 2,
		POINT_BOTTOM_LEFT = 3,
		POINT_MAX_SIZE = 4
	};

	// Takes ownership of the given motion (allocated with new)
	void setMotionTransformPtr(MotionTransform2D* ptr);
	void setMotionColorPtr(MotionColor* ptr);
	// Takes ownership of the given motion
	void setMotionTransform(std::unique_ptr<MotionTransform2D> ptr);
	void setMotionColor(std::unique_ptr<MotionColor> ptr);

	void setup(float now, DrawMode drawMode, glm::vec2 pos, glm::vec2 scale, float width, float height, float degrees, ofColor color, AnchorMode anchor, int pointsInterpolatedMaxSize = 0, bool bStateDisplay = false);
	void setup(float now, DrawMode drawMode, ofImage* image, glm::vec2 pos, glm::vec2 scale, float width, float height, float degrees, AnchorMode anchor, int pointsInterpolatedMaxSize = 0, bool bStateDisplay = false);
	void setup(float now, DrawMode drawMode, ofTexture* texture, glm::vec2 pos, glm::vec2 scale, float width, float height, float degrees, AnchorMode anchor, int pointsInterpolatedMaxSize = 0, bool bStateDisplay = false);
	void setup(float now, DrawMode drawMode, ofTrueTypeFont* ttf, const std::string& strText, glm::vec2 pos, glm::vec2 scale, float degrees, ofColor color, AnchorMode anchor, int pointsInterpolatedMaxSize = 0, bool bStateDisplay = false);
	void setup(float now, glm::vec2 pos, glm::vec2 scale, float width, float height);
	void update(const float currentTime);
	void draw();

	// false when both the transform motion and the color motion are DONE. Updated in update().
	// Use it to remove finished instances from a container.
	// Once it becomes false, it stays false even if a motion is started again (until setup() is called again).
	// DefaultTransform and DefaultColor are DONE from the start, so they do not keep the instance alive.
	bool isAlive() const;

	glm::vec2 getPos() const;
	glm::vec2 getPoint(PointLocation point) const;
	MotionBase::MotionState getStateMotionTransform() const;
	MotionBase::MotionState getStateMotionColor() const;
	MotionTransform2D* getMotionTransform() const;
	MotionColor* getMotionColor() const;
	const std::string& getMotionName() const;
	const std::string& getText() const;
	const std::vector<glm::vec2>& getPointsInterpolated() const;

	void setStateMotionTransform(MotionBase::MotionState state);
	void setPos(glm::vec2 pos);
	void setMirrorMode(bool vertical, bool horizontal);
	void setAnchorMode(AnchorMode anchor);
	void setImage(ofImage* image);
	void setDrawSubsection(float sx, float sy, float sw, float sh);
	bool insideRect(int x, int y) const;
	bool insideCircle(int x, int y) const;
	void setStateInside(bool b);
	void setStateDisplay(bool b);
	// true: images, textures and FBOs are tinted with the color of the color motion.
	// false (default): only the alpha of the color motion is used.
	void setTint(bool b);
	bool isTint() const;
	void setMotionName(const std::string name);
	void setText(const std::string& text);
	void setPointsInterpolatedSize(int size);

private:
	std::string strMotionName = "";
	std::unique_ptr<MotionTransform2D> motionTransform;
	std::unique_ptr<MotionColor> motionColor;
	bool bStateDisplay = false;
	bool bTint = false;
	bool bStateAlive = true;
	bool bStateInside = true;
	DrawMode drawMode = NONE;
	AnchorMode anchor = ANCHOR_CENTER;
	std::vector<glm::vec2> pointsInterpolated;
	ofPolyline polyline;
	ofImage* image = nullptr;
	ofTexture* texture = nullptr;
	ofTrueTypeFont* ttf = nullptr;
	std::string strText;
	ofFbo* fbo = nullptr;

	void setupCommon(float now, DrawMode drawMode, glm::vec2 pos, glm::vec2 scale, float width, float height, float degrees, ofColor color, AnchorMode anchor, int pointsInterpolatedMaxSize, bool bStateDisplay);
	void updateStateAlive();
	glm::vec2 getAnchorPos(float width, float height) const;
	void updateInterpolatedPoints();

	struct DrawSubsection {
		bool bState = false;
		float x = 0.0f;
		float y = 0.0f;
		float width = 0.0f;
		float height = 0.0f;
	} drawSubsection;
};
