#pragma once

#include "ofMain.h"
#include "ofxMotion2D.h"

#include <array>
#include <string>
#include <vector>

// Shows a sample of every motion in a grid of 5 columns x 4 rows.
// Each cell has the same size, and the name of the motion is drawn under it.
class ofApp : public ofBaseApp {

public:
	void setup();
	void update();
	void draw();

private:
	// Restarts all samples every timerSleepTime seconds
	void timer(float now);
	void startAll();

	// Grid layout
	static const int columns = 5;
	static const int rows = 4;
	float cellWidth = 384.0f;
	float cellHeight = 270.0f;
	glm::vec2 cellCenter(int cell) const;  // center of the drawing area of the cell
	glm::vec2 labelPos(int cell) const;
	void drawLabels();

	// Adds a motion to the list of motions to update and draw
	ofxMotion2D& add(ofxMotion2D& motion);

	ofImage image;
	ofTrueTypeFont font;
	ofTrueTypeFont labelFont;

	// Cell names, in grid order (left to right, top to bottom)
	std::vector<std::string> names;

	// Samples
	std::array<ofxMotion2D, 6> motionMoveLiner;
	std::array<ofxMotion2D, 4> motionMoveCurve;
	std::array<ofxMotion2D, 10> motionMoveCircle;
	std::array<ofxMotion2D, 10> motionMoveRadial;
	std::array<ofxMotion2D, 8> motionSpiral;
	std::array<ofxMotion2D, 4> motionRotate;
	ofxMotion2D motionScale;
	std::array<ofxMotion2D, 2> motionBounce;
	std::array<ofxMotion2D, 2> motionOscillate;
	ofxMotion2D motionShake;
	ofxMotion2D motionSpring;
	ofxMotion2D motionProjectile;
	ofxMotion2D motionPath;
	std::array<ofxMotion2D, 3> motionOrbit;
	std::array<ofxMotion2D, 5> motionSineWaveNoise;
	ofxMotion2D motionSkew;
	ofxMotion2D motionFlip;
	ofxMotion2D motionColorGradation;
	ofxMotion2D motionFadeInFadeOut;
	ofxMotion2D motionParallel;
	OFX_MOTION_2D::MoveLinear* parallelLiner = nullptr;
	OFX_MOTION_2D::Rotate* parallelRotate = nullptr;
	OFX_MOTION_2D::Scale* parallelScale = nullptr;

	std::vector<ofxMotion2D*> motions;  // all samples
	bool bToggle = false;               // switches direction every cycle

	float now = 0.0f, delta = 0.0f, fps = 60.0f;
	float timerLapTime = 0.0f;
	float timerSleepTime = 3.0f;
};
