#pragma once

#include "ofMain.h"
#include "ofxMotion2D.h"

#include <array>
#include <string>
#include <vector>

// Shows a sample of every motion in a grid of 6 columns x 5 rows.
// Each cell has the same size, and the name of the motion is drawn under it.
// The grid is laid out in cells of 384 x 270 and scaled to fit the window when drawn.
class ofApp : public ofBaseApp {

public:
	void setup();
	void update();
	void draw();

private:
	// Restarts all samples every timerSleepTime seconds
	void timer(float now);
	void startAll();

	// Cells in grid order (left to right, top to bottom). Change the order here to rearrange the grid.
	enum Cell {
		// Movement
		CELL_MOVE_LINEAR,
		CELL_MOVE_CURVE,
		CELL_MOVE_CIRCLE,
		CELL_MOVE_RADIAL,
		CELL_SPIRAL,
		CELL_PATH,
		// Physics and noise
		CELL_ORBIT,
		CELL_PROJECTILE,
		CELL_SPRING,
		CELL_BOUNCE,
		CELL_SHAKE,
		CELL_SINE_WAVE_NOISE,
		// Rotation, scale and deformation
		CELL_ROTATE,
		CELL_SCALE,
		CELL_OSCILLATE,
		CELL_SKEW,
		CELL_FLIP,
		CELL_PARALLEL,
		// Color changes
		CELL_COLOR_GRADATION,
		CELL_COLOR_SPACE,
		CELL_MULTI_GRADATION,
		CELL_HUE_CYCLE,
		CELL_BRIGHTNESS,
		CELL_SATURATION,
		// Alpha and time-based color
		CELL_FADE_IN_FADE_OUT,
		CELL_BLINK,
		CELL_FLASH,
		CELL_PULSE,
		CELL_FLICKER,
		CELL_TINT,
		CELL_MAX
	};

	// Grid layout
	static const int columns = 6;
	static const int rows = 5;
	float cellWidth = 384.0f;
	float cellHeight = 270.0f;
	glm::vec2 cellCenter(Cell cell) const;  // center of the drawing area of the cell
	glm::vec2 labelPos(Cell cell) const;
	void drawLabels();

	// Adds a motion to the list of motions to update and draw
	ofxMotion2D& add(ofxMotion2D& motion);

	ofImage image;
	ofTrueTypeFont font;
	ofTrueTypeFont labelFont;

	// Cell names, indexed by Cell
	std::vector<std::string> names;

	// Samples
	std::array<ofxMotion2D, 6> motionMoveLinear;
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

	// Color samples
	std::array<ofxMotion2D, 2> motionColorSpace;  // RGB and HSB interpolation
	ofxMotion2D motionBlink;
	ofxMotion2D motionFlash;
	ofxMotion2D motionPulse;
	ofxMotion2D motionHueCycle;
	ofxMotion2D motionMultiGradation;
	ofxMotion2D motionFlicker;
	ofxMotion2D motionBrightness;
	ofxMotion2D motionSaturation;
	ofxMotion2D motionTint;
	OFX_MOTION_2D::MoveLinear* parallelLinear = nullptr;
	OFX_MOTION_2D::Rotate* parallelRotate = nullptr;
	OFX_MOTION_2D::Scale* parallelScale = nullptr;

	std::vector<ofxMotion2D*> motions;  // all samples
	bool bToggle = false;               // switches direction every cycle

	float now = 0.0f, delta = 0.0f, fps = 60.0f;
	float timerLapTime = 0.0f;
	float timerSleepTime = 3.0f;
};
