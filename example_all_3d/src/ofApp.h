#pragma once

#include "ofMain.h"
#include "ofxMotion3D.h"

#include <array>
#include <string>
#include <vector>

// Shows a sample of every 3D motion in a grid of 4 columns x 4 rows.
// Each cell has the same size, and the name of the sample is drawn under it.
// Each cell is drawn with its own viewport and perspective, so a motion in the depth stays inside its cell.
// The samples use screen coordinates for x and y (the z = 0 plane maps to pixels), and z for the depth (+z comes toward the viewer).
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
		CELL_PATH,
		CELL_HELIX,
		// Rotation and scale
		CELL_SPIN,
		CELL_ORBIT,
		CELL_LOOK_AT,
		CELL_SCALE,
		// Physics and noise
		CELL_OSCILLATE,
		CELL_BOUNCE,
		CELL_SHAKE,
		CELL_SINE_WAVE_NOISE,
		// Combination and drawing
		CELL_PARALLEL,
		CELL_DRAW_MODES,
		CELL_COLOR,
		CELL_CUSTOM_DRAWING,
		CELL_MAX
	};

	// Grid layout
	static const int columns = 4;
	static const int rows = 4;
	float cellWidth = 480.0f;
	float cellHeight = 270.0f;
	glm::vec3 cellCenter(Cell cell) const;  // center of the drawing area of the cell (z = 0)
	glm::vec2 labelPos(Cell cell) const;
	void drawCell(Cell cell, float scale, glm::vec2 offset);
	void drawLabels();

	// Creates a motion with a draw mode and adds it to the list of motions to update and draw
	ofxMotion3D& add(Cell cell, ofxMotion3D& motion, std::unique_ptr<MotionTransform3D> transform, std::unique_ptr<MotionColor> color,
		ofxMotion3D::DrawMode drawMode, glm::vec3 pos, glm::vec3 size, ofColor colorInitial);
	// Draws dark edges on a box, so the depth is easy to see
	void drawBoxEdges(const ofxMotion3D& motion);

	std::vector<std::string> names;

	// Samples
	std::array<ofxMotion3D, 3> motionMoveLinear;
	std::array<ofxMotion3D, 2> motionMoveCurve;
	ofxMotion3D motionPath;
	std::array<ofxMotion3D, 6> motionHelix;
	std::array<ofxMotion3D, 3> motionSpin;
	ofxMotion3D motionOrbitCenter;
	std::array<ofxMotion3D, 3> motionOrbit;
	ofxMotion3D motionLookAt;
	ofxMotion3D motionLookAtTarget;
	ofxMotion3D motionScale;
	std::array<ofxMotion3D, 2> motionOscillate;
	std::array<ofxMotion3D, 3> motionBounce;
	ofxMotion3D motionShake;
	std::array<ofxMotion3D, 5> motionSineWaveNoise;
	ofxMotion3D motionParallel;
	OFX_MOTION_3D::MoveLinear* parallelLinear = nullptr;
	OFX_MOTION_3D::Spin* parallelSpin = nullptr;
	OFX_MOTION_3D::Scale* parallelScale = nullptr;
	std::array<ofxMotion3D, 6> motionDrawModes;
	std::array<ofxMotion3D, 2> motionColor;
	ofxMotion3D motionCustom;

	std::vector<ofxMotion3D*> motions;  // all samples
	std::array<std::vector<ofxMotion3D*>, CELL_MAX> cellMotions;  // samples of each cell
	std::vector<ofxMotion3D*> boxes;    // samples drawn as boxes (edges are added)
	bool bToggle = false;               // switches direction every cycle
	int lookAtIndex = 0;

	float now = 0.0f, delta = 0.0f, fps = 60.0f;
	float timerLapTime = 0.0f;
	float timerSleepTime = 3.0f;
};
