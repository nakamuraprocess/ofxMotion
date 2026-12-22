#include "ofApp.h"

using DM = ofxMotion3D::DrawMode;
using namespace OFX_MOTION_3D;

namespace {
	ofColor randomColor() {
		ofColor color;
		color.setHsb(ofRandom(0, 255), 160, 230);
		return color;
	}

	std::unique_ptr<DefaultColor> noColorMotion() {
		return std::make_unique<DefaultColor>();
	}
}

//--------------------------------------------------------------
void ofApp::setup() {
	ofSetFrameRate((int)fps);
	ofSetVerticalSync(true);
	delta = 1.0f / fps;
	ofSetBackgroundColor(255, 255, 255);

	names.resize(CELL_MAX);
	names[CELL_MOVE_LINEAR] = "MoveLinear";
	names[CELL_MOVE_CURVE] = "MoveCurve";
	names[CELL_PATH] = "Path";
	names[CELL_HELIX] = "Helix";
	names[CELL_SPIN] = "Spin";
	names[CELL_ORBIT] = "Orbit";
	names[CELL_LOOK_AT] = "LookAt";
	names[CELL_SCALE] = "Scale";
	names[CELL_OSCILLATE] = "Oscillate";
	names[CELL_BOUNCE] = "Bounce";
	names[CELL_SHAKE] = "Shake";
	names[CELL_SINE_WAVE_NOISE] = "SineWaveNoise";
	names[CELL_PARALLEL] = "Parallel";
	names[CELL_DRAW_MODES] = "Draw modes";
	names[CELL_COLOR] = "Color motions";
	names[CELL_CUSTOM_DRAWING] = "begin() / end()";

	glm::vec3 c;

	// MoveLinear (x, depth, and both)
	c = cellCenter(CELL_MOVE_LINEAR);
	for (int i = 0; i < (int)motionMoveLinear.size(); i++) {
		auto& m = add(CELL_MOVE_LINEAR, motionMoveLinear[i], std::make_unique<MoveLinear>(), noColorMotion(), DM::BOX, c + glm::vec3(-150, -60 + 60 * i, 0), glm::vec3(36), randomColor());
		boxes.push_back(&m);
	}

	// MoveCurve (bulging upward / toward the viewer)
	c = cellCenter(CELL_MOVE_CURVE);
	for (int i = 0; i < (int)motionMoveCurve.size(); i++) {
		add(CELL_MOVE_CURVE, motionMoveCurve[i], std::make_unique<MoveCurve>(), noColorMotion(), DM::SPHERE, c + glm::vec3(-150, 0, 0), glm::vec3(36), randomColor());
	}

	// Path (a flat box facing the direction of travel)
	c = cellCenter(CELL_PATH);
	boxes.push_back(&add(CELL_PATH, motionPath, std::make_unique<Path>(), noColorMotion(), DM::BOX, c + glm::vec3(-150, 60, 0), glm::vec3(50, 14, 24), randomColor()));

	// Helix
	c = cellCenter(CELL_HELIX);
	ofColor helixColor = randomColor();
	for (int i = 0; i < (int)motionHelix.size(); i++) {
		add(CELL_HELIX, motionHelix[i], std::make_unique<Helix>(), noColorMotion(), DM::SPHERE, c + glm::vec3(0, 90, 0), glm::vec3(22), helixColor);
	}

	// Spin (around X, Y and Z)
	c = cellCenter(CELL_SPIN);
	for (int i = 0; i < (int)motionSpin.size(); i++) {
		boxes.push_back(&add(CELL_SPIN, motionSpin[i], std::make_unique<Spin>(), noColorMotion(), DM::BOX, c + glm::vec3(-130 + 130 * i, 0, 0), glm::vec3(70), randomColor()));
	}

	// Orbit (boxes revolving around a sphere on a tilted axis)
	c = cellCenter(CELL_ORBIT);
	add(CELL_ORBIT, motionOrbitCenter, std::make_unique<DefaultTransform>(), noColorMotion(), DM::SPHERE, c, glm::vec3(40), ofColor(120));
	motionOrbitCenter.setStateDisplay(true);
	for (int i = 0; i < (int)motionOrbit.size(); i++) {
		boxes.push_back(&add(CELL_ORBIT, motionOrbit[i], std::make_unique<Orbit>(), noColorMotion(), DM::BOX, c + glm::vec3(70 + 35 * i, 0, 0), glm::vec3(22), randomColor()));
	}

	// LookAt (a long box turning toward the small sphere)
	c = cellCenter(CELL_LOOK_AT);
	boxes.push_back(&add(CELL_LOOK_AT, motionLookAt, std::make_unique<LookAt>(), noColorMotion(), DM::BOX, c, glm::vec3(90, 16, 16), randomColor()));
	add(CELL_LOOK_AT, motionLookAtTarget, std::make_unique<DefaultTransform>(), noColorMotion(), DM::SPHERE, c + glm::vec3(150, 0, 0), glm::vec3(20), ofColor(230, 60, 60));
	motionLookAtTarget.setStateDisplay(true);

	// Scale
	c = cellCenter(CELL_SCALE);
	boxes.push_back(&add(CELL_SCALE, motionScale, std::make_unique<Scale>(), noColorMotion(), DM::BOX, c, glm::vec3(70), randomColor()));

	// Oscillate (a swinging box and a beating sphere)
	c = cellCenter(CELL_OSCILLATE);
	boxes.push_back(&add(CELL_OSCILLATE, motionOscillate[0], std::make_unique<Oscillate>(), noColorMotion(), DM::BOX, c + glm::vec3(-90, 0, 0), glm::vec3(20, 130, 20), randomColor()));
	add(CELL_OSCILLATE, motionOscillate[1], std::make_unique<Oscillate>(), noColorMotion(), DM::SPHERE, c + glm::vec3(90, 0, 0), glm::vec3(70), randomColor());

	// Bounce
	c = cellCenter(CELL_BOUNCE);
	for (int i = 0; i < (int)motionBounce.size(); i++) {
		add(CELL_BOUNCE, motionBounce[i], std::make_unique<Bounce>(), noColorMotion(), DM::SPHERE, c + glm::vec3(-120 + 120 * i, 70, 0), glm::vec3(40), randomColor());
	}

	// Shake
	c = cellCenter(CELL_SHAKE);
	boxes.push_back(&add(CELL_SHAKE, motionShake, std::make_unique<Shake>(), noColorMotion(), DM::BOX, c, glm::vec3(80), randomColor()));

	// SineWaveNoise (keeps wandering)
	c = cellCenter(CELL_SINE_WAVE_NOISE);
	for (int i = 0; i < (int)motionSineWaveNoise.size(); i++) {
		auto& m = add(CELL_SINE_WAVE_NOISE, motionSineWaveNoise[i], std::make_unique<SineWaveNoise>(), noColorMotion(), DM::SPHERE, c, glm::vec3(24), randomColor());
		m.getMotionTransform()->startSineWaveNoise(glm::vec3(170, 80, 150), 0.4, c, 9999.0, 0.0, ofxeasing::linear::easeNone);
	}

	// Parallel (MoveLinear + Spin + Scale at the same time)
	c = cellCenter(CELL_PARALLEL);
	auto parallel = std::make_unique<Parallel>();
	parallelLinear = parallel->add(std::make_unique<MoveLinear>());
	parallelSpin = parallel->add(std::make_unique<Spin>());
	parallelScale = parallel->add(std::make_unique<Scale>());
	boxes.push_back(&add(CELL_PARALLEL, motionParallel, std::move(parallel), noColorMotion(), DM::BOX, c + glm::vec3(-140, 0, 0), glm::vec3(40), randomColor()));

	// Draw modes (each shape spins slowly)
	c = cellCenter(CELL_DRAW_MODES);
	DM modes[] = { DM::BOX, DM::SPHERE, DM::ICO_SPHERE, DM::CONE, DM::CYLINDER, DM::PLANE };
	for (int i = 0; i < (int)motionDrawModes.size(); i++) {
		glm::vec3 p = c + glm::vec3(-130 + 130 * (i % 3), -50 + 100 * (i / 3), 0);
		auto& m = add(CELL_DRAW_MODES, motionDrawModes[i], std::make_unique<Spin>(), noColorMotion(), modes[i], p, glm::vec3(60), randomColor());
		m.setStateDisplay(true);
		m.getMotionTransform()->startSpin(glm::vec3(1, 1, 0), 360.0f * 100, 600.0, 0.0, ofxeasing::linear::easeNone);
		if (modes[i] == DM::BOX) boxes.push_back(&m);
	}

	// Color motions (the color motions of 2D can be used as they are)
	c = cellCenter(CELL_COLOR);
	boxes.push_back(&add(CELL_COLOR, motionColor[0], std::make_unique<Spin>(), std::make_unique<HueCycle>(), DM::BOX, c + glm::vec3(-90, 0, 0), glm::vec3(80), ofColor(255, 60, 60)));
	add(CELL_COLOR, motionColor[1], std::make_unique<DefaultTransform>(), std::make_unique<Pulse>(), DM::SPHERE, c + glm::vec3(90, 0, 0), glm::vec3(90), ofColor(80, 120, 230));
	motionColor[1].setStateDisplay(true);

	// begin() / end() (draws axes with the position and orientation of the motion)
	c = cellCenter(CELL_CUSTOM_DRAWING);
	add(CELL_CUSTOM_DRAWING, motionCustom, std::make_unique<Spin>(), noColorMotion(), DM::NONE, c, glm::vec3(1), ofColor(0));

	startAll();
}

//--------------------------------------------------------------
void ofApp::update() {
	now += delta;
	timer(now);

	for (auto* m : motions) {
		m->update(now);
	}
}

//--------------------------------------------------------------
void ofApp::draw() {
	// Scale the grid to fit the window, keeping the aspect ratio
	float gridWidth = cellWidth * columns;
	float gridHeight = cellHeight * rows;
	float scale = std::min(ofGetWidth() / gridWidth, ofGetHeight() / gridHeight);
	glm::vec2 offset((ofGetWidth() - gridWidth * scale) * 0.5f, (ofGetHeight() - gridHeight * scale) * 0.5f);

	for (int i = 0; i < CELL_MAX; i++) {
		drawCell(Cell(i), scale, offset);
	}

	ofPushMatrix();
	ofTranslate(offset.x, offset.y);
	ofScale(scale, scale, scale);
	drawLabels();
	ofPopMatrix();
}

//--------------------------------------------------------------
void ofApp::drawCell(Cell cell, float scale, glm::vec2 offset) {
	// Viewport of the cell in window pixels, with a perspective centered on the cell
	glm::vec2 origin(cellWidth * (cell % columns), cellHeight * (cell / columns));
	ofRectangle viewport(offset.x + origin.x * scale, offset.y + origin.y * scale, cellWidth * scale, cellHeight * scale);

	ofPushView();
	ofViewport(viewport);
	ofSetupScreenPerspective(viewport.width, viewport.height);
	ofScale(scale, scale, scale);
	ofTranslate(-origin.x, -origin.y);  // grid coordinates -> coordinates in the cell

	ofEnableDepthTest();
	for (auto* m : cellMotions[cell]) {
		m->draw();
		if (std::find(boxes.begin(), boxes.end(), m) != boxes.end()) {
			drawBoxEdges(*m);
		}
	}

	// begin() / end(): your own drawing with the position and orientation of the motion
	if (cell == CELL_CUSTOM_DRAWING) {
		motionCustom.begin();
		ofDrawAxis(80);
		ofPushStyle();
		ofNoFill();
		ofSetColor(60);
		ofDrawBox(0, 0, 0, 100, 100, 100);
		ofPopStyle();
		motionCustom.end();
	}
	ofDisableDepthTest();

	ofPopView();
}

//--------------------------------------------------------------
void ofApp::timer(float now) {
	if (now - timerLapTime >= timerSleepTime) {
		timerLapTime = now;
		startAll();
	}
}

//--------------------------------------------------------------
void ofApp::startAll() {
	bToggle = !bToggle;
	glm::vec3 c;

	// MoveLinear: x / into the depth / both
	c = cellCenter(CELL_MOVE_LINEAR);
	glm::vec3 linearDistance[] = { glm::vec3(300, 0, 0), glm::vec3(300, 0, -500), glm::vec3(300, 0, 250) };
	for (int i = 0; i < (int)motionMoveLinear.size(); i++) {
		glm::vec3 from = c + glm::vec3(-150, -60 + 60 * i, 0);
		motionMoveLinear[i].getMotionTransform()->startMoveLinear(from, from + linearDistance[i], 1.5, 0.0, ofxeasing::cubic::easeInOut);
	}

	// MoveCurve
	c = cellCenter(CELL_MOVE_CURVE);
	glm::vec3 bulges[] = { glm::vec3(0, -90, 0), glm::vec3(0, 0, 250) };
	for (int i = 0; i < (int)motionMoveCurve.size(); i++) {
		motionMoveCurve[i].getMotionTransform()->startMoveCurve(c + glm::vec3(-150, 0, 0), c + glm::vec3(150, 40 * i, 0), bulges[i], 1.5, 0.0, ofxeasing::cubic::easeInOut);
	}

	// Path (a loop that also goes into the depth)
	c = cellCenter(CELL_PATH);
	std::vector<glm::vec3> points = {
		c + glm::vec3(-150, 60, 0), c + glm::vec3(0, 60, 200), c + glm::vec3(150, 60, 0),
		c + glm::vec3(150, -60, -200), c + glm::vec3(0, -60, 0), c + glm::vec3(-150, -60, -200), c + glm::vec3(-150, 60, 0)
	};
	motionPath.getMotionTransform()->startPath(points, true, true, 2.6, 0.0, ofxeasing::linear::easeNone);

	// Helix (spheres climbing one after another)
	c = cellCenter(CELL_HELIX);
	for (int i = 0; i < (int)motionHelix.size(); i++) {
		motionHelix[i].setPos(c + glm::vec3(0, 90, 0));
		motionHelix[i].getMotionTransform()->startHelix(glm::vec3(0, -180, 0), 70, 1.5, 1.8, 0.12 * i, ofxeasing::sine::easeInOut);
	}

	// Spin around X, Y and Z
	glm::vec3 axes[] = { glm::vec3(1, 0, 0), glm::vec3(0, 1, 0), glm::vec3(0, 0, 1) };
	for (int i = 0; i < (int)motionSpin.size(); i++) {
		motionSpin[i].getMotionTransform()->startSpin(axes[i], 180.0, 1.5, 0.0, ofxeasing::cubic::easeInOut);
	}

	// Orbit on a tilted axis, each box turning with its orbit
	c = cellCenter(CELL_ORBIT);
	for (int i = 0; i < (int)motionOrbit.size(); i++) {
		motionOrbit[i].getMotionTransform()->startOrbit(c, glm::vec3(0, 1, 0.4), 360.0, true, 2.5, 0.0, ofxeasing::cubic::easeInOut);
	}

	// LookAt: the target moves to the next corner, and the box turns toward it
	c = cellCenter(CELL_LOOK_AT);
	glm::vec3 targets[] = { glm::vec3(150, 0, 0), glm::vec3(0, -80, 150), glm::vec3(-150, 40, 0), glm::vec3(0, 60, -200) };
	lookAtIndex = (lookAtIndex + 1) % 4;
	glm::vec3 target = c + targets[lookAtIndex];
	motionLookAtTarget.setPos(target);
	motionLookAt.getMotionTransform()->startLookAt(target, 0.8, 0.0, ofxeasing::back::easeOut);

	// Scale (wide and thin, then back)
	glm::vec3 scaleA(1, 1, 1);
	glm::vec3 scaleB(2.5, 0.4, 1.5);
	motionScale.getMotionTransform()->startScale(bToggle ? scaleA : scaleB, bToggle ? scaleB : scaleA, 1.0, 0.0, ofxeasing::back::easeOut);

	// Oscillate (the swing fades out, the beat keeps the same size)
	motionOscillate[0].getMotionTransform()->startOscillate(MotionTransform3D::OSCILLATE_ROTATION, glm::vec3(0, 0, 40), glm::vec3(0, 0, 0), 1.0, 2.0, 0.0, ofxeasing::linear::easeNone);
	motionOscillate[1].getMotionTransform()->startOscillate(MotionTransform3D::OSCILLATE_SCALE, glm::vec3(0.3, 0.3, 0.3), 2.0, 2.0, 0.0, ofxeasing::linear::easeNone);

	// Bounce (one after another)
	for (int i = 0; i < (int)motionBounce.size(); i++) {
		motionBounce[i].getMotionTransform()->startBounce(glm::vec3(0, -140, 0), 3, 1.8, 0.15 * i);
	}

	// Shake (strongly in the depth)
	motionShake.getMotionTransform()->startShake(glm::vec3(20, 20, 80), 20.0, 1.0, 0.0, ofxeasing::quad::easeOut);

	// Parallel (goes back and forth while spinning and growing)
	c = cellCenter(CELL_PARALLEL);
	glm::vec3 left = c + glm::vec3(-140, 0, 0);
	glm::vec3 right = c + glm::vec3(140, 0, 0);
	parallelLinear->startMoveLinear(bToggle ? left : right, bToggle ? right : left, 1.5, 0.0, ofxeasing::cubic::easeInOut);
	parallelSpin->startSpin(glm::vec3(0, 1, 1), 360.0, 1.5, 0.0, ofxeasing::cubic::easeInOut);
	parallelScale->startScale(glm::vec3(1, 1, 1), glm::vec3(2, 2, 2), 1.5, 0.0, ofxeasing::cubic::easeInOut);

	// Color motions: HueCycle on a spinning box, Pulse on a sphere
	motionColor[0].getMotionTransform()->startSpin(glm::vec3(1, 1, 0), 360.0, 3.0, 0.0, ofxeasing::linear::easeNone);
	motionColor[0].getMotionColor()->startHueCycle(1.0, 3.0, 0.0, ofxeasing::linear::easeNone);
	motionColor[1].getMotionColor()->startPulse(ofColor(250, 220, 90), 1.0, 3.0, 0.0, ofxeasing::sine::easeInOut);

	// begin() / end()
	motionCustom.getMotionTransform()->startSpin(glm::vec3(1, 1, 0), 360.0, 3.0, 0.0, ofxeasing::linear::easeNone);
}

//--------------------------------------------------------------
ofxMotion3D& ofApp::add(Cell cell, ofxMotion3D& motion, std::unique_ptr<MotionTransform3D> transform, std::unique_ptr<MotionColor> color,
	ofxMotion3D::DrawMode drawMode, glm::vec3 pos, glm::vec3 size, ofColor colorInitial) {
	motion.setMotionTransform(std::move(transform));
	motion.setMotionColor(std::move(color));
	motion.setup(now, drawMode, pos, size, colorInitial);
	motion.setStateDisplay(true);
	motions.push_back(&motion);
	cellMotions[cell].push_back(&motion);
	return motion;
}

//--------------------------------------------------------------
void ofApp::drawBoxEdges(const ofxMotion3D& motion) {
	glm::vec3 size = motion.getSize() * 1.01f;
	ofPushStyle();
	ofNoFill();
	ofSetColor(0, 90);
	ofPushMatrix();
	ofMultMatrix(motion.getTransformMatrix());
	ofDrawBox(0, 0, 0, size.x, size.y, size.z);
	ofPopMatrix();
	ofPopStyle();
}

//--------------------------------------------------------------
glm::vec3 ofApp::cellCenter(Cell cell) const {
	int column = cell % columns;
	int row = cell / columns;
	// The drawing area is a little above the middle of the cell, so the depth fits above the label
	return glm::vec3(cellWidth * (column + 0.5f), cellHeight * row + 115.0f, 0.0f);
}

//--------------------------------------------------------------
glm::vec2 ofApp::labelPos(Cell cell) const {
	int column = cell % columns;
	int row = cell / columns;
	return glm::vec2(cellWidth * (column + 0.5f), cellHeight * row + 250.0f);
}

//--------------------------------------------------------------
void ofApp::drawLabels() {
	ofPushStyle();
	ofSetColor(90);
	for (int i = 0; i < CELL_MAX; i++) {
		glm::vec2 p = labelPos(Cell(i));
		// Bitmap characters are 8 px wide
		ofDrawBitmapString(names[i], p.x - names[i].size() * 4.0f, p.y);
	}
	ofPopStyle();
}
