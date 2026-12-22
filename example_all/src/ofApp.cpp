#include "ofApp.h"

using DM = ofxMotion2D::DrawMode;
using AM = ofxMotion2D::AnchorMode;

namespace {
	ofColor randomColor() {
		return ofColor(ofRandom(0, 255), ofRandom(0, 255), ofRandom(0, 255));
	}
}

//--------------------------------------------------------------
void ofApp::setup() {
	ofSetFrameRate((int)fps);
	ofSetVerticalSync(true);
	delta = 1.0f / fps;
	ofSetBackgroundColor(255, 255, 255);
	ofSetCircleResolution(48);

	image.load("ofLogo.png");
	font.load("NotoSansCJKjp-Regular.otf", 16);
	labelFont.load("NotoSansCJKjp-Regular.otf", 13);

	names = {
		"MoveLiner", "MoveCurve", "MoveCircle", "MoveRadial", "Spiral",
		"Rotate", "Scale", "Bounce", "Oscillate", "Shake",
		"Spring", "Projectile", "Path", "Orbit", "SineWaveNoise",
		"Skew", "Flip", "ColorGradation", "FadeInFadeOut", "Parallel"
	};

	glm::vec2 c;
	glm::vec2 one(1.0, 1.0);

	// 0: MoveLiner (one easing per row)
	c = cellCenter(0);
	for (int i = 0; i < (int)motionMoveLiner.size(); i++) {
		auto& m = add(motionMoveLiner[i]);
		m.setMotionTransform(std::make_unique<OFX_MOTION_2D::MoveLinear>());
		m.setMotionColor(std::make_unique<DefaultColor>());
		m.setup(now, DM::RECT, glm::vec2(c.x - 140, c.y - 75 + 30 * i), one, 16, 16, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);
	}

	// 1: MoveCurve (different bulges and easings)
	c = cellCenter(1);
	for (int i = 0; i < (int)motionMoveCurve.size(); i++) {
		auto& m = add(motionMoveCurve[i]);
		m.setMotionTransform(std::make_unique<OFX_MOTION_2D::MoveCurve>());
		m.setMotionColor(std::make_unique<DefaultColor>());
		m.setup(now, DM::CIRCLE, glm::vec2(c.x - 140, c.y), one, 14, 14, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);
	}

	// 2: MoveCircle (text moving along an ellipse)
	c = cellCenter(2);
	for (int i = 0; i < (int)motionMoveCircle.size(); i++) {
		auto& m = add(motionMoveCircle[i]);
		m.setMotionTransform(std::make_unique<OFX_MOTION_2D::MoveCircle>());
		m.setMotionColor(std::make_unique<DefaultColor>());
		m.setup(now, DM::TEXT, &font, ofToString(i), c, one, 0.0f, ofColor(65, 56, 56, 220), AM::ANCHOR_CENTER, 0, true);
	}

	// 3: MoveRadial
	c = cellCenter(3);
	for (int i = 0; i < (int)motionMoveRadial.size(); i++) {
		auto& m = add(motionMoveRadial[i]);
		m.setMotionTransform(std::make_unique<OFX_MOTION_2D::MoveRadial>());
		m.setMotionColor(std::make_unique<DefaultColor>());
		m.setup(now, DM::CIRCLE, c, one, 14, 14, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, false);
	}

	// 4: Spiral
	c = cellCenter(4);
	ofColor spiralColor = randomColor();
	for (int i = 0; i < (int)motionSpiral.size(); i++) {
		auto& m = add(motionSpiral[i]);
		m.setMotionTransform(std::make_unique<OFX_MOTION_2D::Spiral>());
		m.setMotionColor(std::make_unique<DefaultColor>());
		m.setup(now, DM::CIRCLE, c, one, 12, 12, 0.0f, spiralColor, AM::ANCHOR_CENTER, 0, true);
	}

	// 5: Rotate (three bars and a triangle rotating around an offset anchor)
	c = cellCenter(5);
	for (int i = 0; i < 3; i++) {
		auto& m = add(motionRotate[i]);
		m.setMotionTransform(std::make_unique<OFX_MOTION_2D::Rotate>());
		m.setMotionColor(std::make_unique<DefaultColor>());
		m.setup(now, DM::RECT, c, one, 200, 8, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);
	}
	{
		auto& m = add(motionRotate[3]);
		m.setMotionTransform(std::make_unique<OFX_MOTION_2D::Rotate>());
		m.setMotionColor(std::make_unique<DefaultColor>());
		m.setup(now, DM::TRIANGLE, c, one, 22, 22, 0.0f, randomColor(), AM::ANCHOR_TOP_LEFT, 0, true);
	}

	// 6: Scale
	c = cellCenter(6);
	add(motionScale);
	motionScale.setMotionTransform(std::make_unique<OFX_MOTION_2D::Scale>());
	motionScale.setMotionColor(std::make_unique<DefaultColor>());
	motionScale.setup(now, DM::CIRCLE, c, one, 40, 40, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);

	// 7: Bounce
	c = cellCenter(7);
	glm::vec2 bounceSize[2] = { glm::vec2(100, 50), glm::vec2(60, 30) };
	for (int i = 0; i < (int)motionBounce.size(); i++) {
		auto& m = add(motionBounce[i]);
		m.setMotionTransform(std::make_unique<OFX_MOTION_2D::Bounce>());
		m.setMotionColor(std::make_unique<DefaultColor>());
		m.setup(now, DM::CIRCLE, glm::vec2(c.x - 60 + 130 * i, c.y), one, bounceSize[i].x, bounceSize[i].y, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);
	}

	// 8: Oscillate (a swinging bar and a beating circle)
	c = cellCenter(8);
	for (int i = 0; i < (int)motionOscillate.size(); i++) {
		auto& m = add(motionOscillate[i]);
		m.setMotionTransform(std::make_unique<OFX_MOTION_2D::Oscillate>());
		m.setMotionColor(std::make_unique<DefaultColor>());
	}
	motionOscillate[0].setup(now, DM::RECT, glm::vec2(c.x - 60, c.y), one, 12, 120, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);
	motionOscillate[1].setup(now, DM::CIRCLE, glm::vec2(c.x + 60, c.y), one, 50, 50, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);

	// 9: Shake
	c = cellCenter(9);
	add(motionShake);
	motionShake.setMotionTransform(std::make_unique<OFX_MOTION_2D::Shake>());
	motionShake.setMotionColor(std::make_unique<DefaultColor>());
	motionShake.setup(now, DM::RECT, c, one, 70, 70, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);

	// 10: Spring
	c = cellCenter(10);
	add(motionSpring);
	motionSpring.setMotionTransform(std::make_unique<OFX_MOTION_2D::Spring>());
	motionSpring.setMotionColor(std::make_unique<DefaultColor>());
	motionSpring.setup(now, DM::CIRCLE, glm::vec2(c.x, c.y - 60), one, 30, 30, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);

	// 11: Projectile
	c = cellCenter(11);
	add(motionProjectile);
	motionProjectile.setMotionTransform(std::make_unique<OFX_MOTION_2D::Projectile>());
	motionProjectile.setMotionColor(std::make_unique<DefaultColor>());
	motionProjectile.setup(now, DM::RECT, glm::vec2(c.x - 120, c.y + 50), one, 28, 10, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);

	// 12: Path
	c = cellCenter(12);
	add(motionPath);
	motionPath.setMotionTransform(std::make_unique<OFX_MOTION_2D::Path>());
	motionPath.setMotionColor(std::make_unique<DefaultColor>());
	motionPath.setup(now, DM::RECT, glm::vec2(c.x - 120, c.y - 70), one, 24, 10, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);

	// 13: Orbit (three squares at different radii)
	c = cellCenter(13);
	for (int i = 0; i < (int)motionOrbit.size(); i++) {
		auto& m = add(motionOrbit[i]);
		m.setMotionTransform(std::make_unique<OFX_MOTION_2D::Orbit>());
		m.setMotionColor(std::make_unique<DefaultColor>());
		m.setup(now, DM::RECT, glm::vec2(c.x + 35 + 25 * i, c.y), one, 16, 16, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);
	}

	// 14: SineWaveNoise (keeps wandering; the setup position is the noise seed)
	c = cellCenter(14);
	for (int i = 0; i < (int)motionSineWaveNoise.size(); i++) {
		auto& m = add(motionSineWaveNoise[i]);
		m.setMotionTransform(std::make_unique<OFX_MOTION_2D::SineWaveNoise>());
		m.setMotionColor(std::make_unique<DefaultColor>());
		m.setup(now, DM::RECT, glm::vec2(ofRandom(0, 5), ofRandom(0, 5)), one, 60, 6, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);
		m.getMotionTransform()->startSineWaveNoise(glm::vec2(130, 80), 0.425, c, 9999.0, 0.0, ofxeasing::linear::easeNone);
	}

	// 15: Skew
	c = cellCenter(15);
	add(motionSkew);
	motionSkew.setMotionTransform(std::make_unique<OFX_MOTION_2D::Skew>());
	motionSkew.setMotionColor(std::make_unique<DefaultColor>());
	motionSkew.setup(now, DM::RECT, c, one, 90, 90, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);

	// 16: Flip (the image makes the flipping easy to see)
	c = cellCenter(16);
	float imageWidth = 200;
	float imageHeight = image.getHeight() * imageWidth / image.getWidth();
	add(motionFlip);
	motionFlip.setMotionTransform(std::make_unique<OFX_MOTION_2D::Flip>());
	motionFlip.setMotionColor(std::make_unique<DefaultColor>());
	motionFlip.setup(now, DM::IMAGE, &image, c, one, imageWidth, imageHeight, 0.0f, AM::ANCHOR_CENTER, 0, true);

	// 17: ColorGradation
	c = cellCenter(17);
	add(motionColorGradation);
	motionColorGradation.setMotionTransform(std::make_unique<OFX_MOTION_2D::DefaultTransform>());
	motionColorGradation.setMotionColor(std::make_unique<ColorGradation>());
	motionColorGradation.setup(now, DM::RECT, c, one, 220, 120, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);

	// 18: FadeInFadeOut
	c = cellCenter(18);
	add(motionFadeInFadeOut);
	motionFadeInFadeOut.setMotionTransform(std::make_unique<OFX_MOTION_2D::DefaultTransform>());
	motionFadeInFadeOut.setMotionColor(std::make_unique<FadeInFadeOut>());
	motionFadeInFadeOut.setup(now, DM::IMAGE, &image, c, one, imageWidth, imageHeight, 0.0f, AM::ANCHOR_CENTER);

	// 19: Parallel (MoveLiner + Rotate + Scale at the same time)
	c = cellCenter(19);
	auto parallel = std::make_unique<OFX_MOTION_2D::Parallel>();
	parallelLiner = parallel->add(std::make_unique<OFX_MOTION_2D::MoveLinear>());
	parallelRotate = parallel->add(std::make_unique<OFX_MOTION_2D::Rotate>());
	parallelScale = parallel->add(std::make_unique<OFX_MOTION_2D::Scale>());
	add(motionParallel);
	motionParallel.setMotionTransform(std::move(parallel));
	motionParallel.setMotionColor(std::make_unique<DefaultColor>());
	motionParallel.setup(now, DM::RECT, glm::vec2(c.x - 120, c.y), one, 30, 30, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);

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
	drawLabels();
	for (auto* m : motions) {
		m->draw();
	}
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
	glm::vec2 c;

	// 0: MoveLiner
	c = cellCenter(0);
	ofxeasing::function linerEasings[] = {
		ofxeasing::quart::easeOut, ofxeasing::quad::easeOut, ofxeasing::linear::easeNone,
		ofxeasing::quart::easeIn, ofxeasing::exp::easeIn, ofxeasing::back::easeIn
	};
	for (int i = 0; i < (int)motionMoveLiner.size(); i++) {
		float y = c.y - 75 + 30 * i;
		motionMoveLiner[i].getMotionTransform()->startMoveLinear(glm::vec2(c.x - 140, y), glm::vec2(c.x + 140, y), 1.0, 0.0, linerEasings[i]);
	}

	// 1: MoveCurve
	c = cellCenter(1);
	float curveRadius[] = { -80, -40, 40, 80 };
	ofxeasing::function curveEasings[] = {
		ofxeasing::quart::easeOut, ofxeasing::linear::easeNone, ofxeasing::quart::easeIn, ofxeasing::back::easeIn
	};
	for (int i = 0; i < (int)motionMoveCurve.size(); i++) {
		motionMoveCurve[i].getMotionTransform()->startMoveCurve(glm::vec2(c.x - 140, c.y), glm::vec2(c.x + 140, c.y), curveRadius[i], 1.0, 0.0, curveEasings[i]);
	}

	// 2: MoveCircle
	for (int i = 0; i < (int)motionMoveCircle.size(); i++) {
		float radian = TWO_PI / motionMoveCircle.size() * i;
		motionMoveCircle[i].getMotionTransform()->startMoveCircle(radian, glm::vec2(130, 75), 3.0, 0.0, ofxeasing::cubic::easeOut);
	}

	// 3: MoveRadial
	for (int i = 0; i < (int)motionMoveRadial.size(); i++) {
		float radian = TWO_PI / motionMoveRadial.size() * i;
		motionMoveRadial[i].getMotionTransform()->startMoveRadial(radian, glm::vec2(0, 0), glm::vec2(90, 90), 1.5, 0.1 * i, ofxeasing::quart::easeOut);
	}

	// 4: Spiral
	c = cellCenter(4);
	for (int i = 0; i < (int)motionSpiral.size(); i++) {
		float radian = TWO_PI / motionSpiral.size() * i;
		motionSpiral[i].getMotionTransform()->startSpiral(c, radian, 1.0, glm::vec2(0, 0), glm::vec2(90, 90), 1.5, 0.05 * i, ofxeasing::quad::easeOut);
	}

	// 5: Rotate (amount of rotation, anchor offset for the triangle)
	motionRotate[0].getMotionTransform()->startRotate(5.0, 0.0, 0.5, ofxeasing::quart::easeOut);
	motionRotate[1].getMotionTransform()->startRotate(30.0, 0.0, 0.5, ofxeasing::quart::easeOut);
	motionRotate[2].getMotionTransform()->startRotate(30.0, 0.0, 3.0, ofxeasing::linear::easeNone);
	motionRotate[3].getMotionTransform()->startRotate(180.0, 60.0, 3.0, ofxeasing::linear::easeNone);

	// 6: Scale
	motionScale.getMotionTransform()->startScale(glm::vec2(1.0, 1.0), glm::vec2(4.0, 4.0), 0.5, 0.0, ofxeasing::quart::easeOut);

	// 7: Bounce
	for (auto& m : motionBounce) {
		m.getMotionTransform()->startBounce();
	}

	// 8: Oscillate (the swing fades out, the beat keeps the same size)
	motionOscillate[0].getMotionTransform()->startOscillate(MotionTransform2D::OSCILLATE_ROTATION, glm::vec2(40, 0), glm::vec2(0, 0), 1.0, 2.0, 0.0, ofxeasing::linear::easeNone);
	motionOscillate[1].getMotionTransform()->startOscillate(MotionTransform2D::OSCILLATE_SCALE, glm::vec2(0.4, 0.4), 2.0, 2.0, 0.0, ofxeasing::linear::easeNone);

	// 9: Shake
	motionShake.getMotionTransform()->startShake(glm::vec2(20, 20), 25.0, 0.8, 0.0, ofxeasing::quad::easeOut);

	// 10: Spring (moves up and down alternately)
	c = cellCenter(10);
	float springY = bToggle ? c.y + 60 : c.y - 60;
	motionSpring.getMotionTransform()->startSpring(glm::vec2(c.x, springY), 200.0, 10.0, 0.0);

	// 11: Projectile (thrown from the same position every time)
	c = cellCenter(11);
	motionProjectile.setPos(glm::vec2(c.x - 120, c.y + 50));
	motionProjectile.getMotionTransform()->startProjectile(glm::vec2(240, -400), glm::vec2(0, 800), true, 1.0, 0.0);

	// 12: Path (a smooth Z shape, facing the direction of travel)
	c = cellCenter(12);
	std::vector<glm::vec2> points = {
		glm::vec2(c.x - 120, c.y - 70), glm::vec2(c.x + 120, c.y - 70),
		glm::vec2(c.x - 120, c.y + 70), glm::vec2(c.x + 120, c.y + 70)
	};
	motionPath.getMotionTransform()->startPath(points, true, true, 2.0, 0.0, ofxeasing::cubic::easeInOut);

	// 13: Orbit (alternate directions, each square turns with its orbit)
	c = cellCenter(13);
	for (int i = 0; i < (int)motionOrbit.size(); i++) {
		float sweep = (i % 2 == 0) ? 360.0f : -360.0f;
		motionOrbit[i].getMotionTransform()->startOrbit(c, sweep, true, 2.0, 0.0, ofxeasing::cubic::easeInOut);
	}

	// 14: SineWaveNoise keeps running from setup()

	// 15: Skew (slants left and right alternately)
	glm::vec2 skewFrom = bToggle ? glm::vec2(-30, 0) : glm::vec2(30, 0);
	motionSkew.getMotionTransform()->startSkew(skewFrom, -skewFrom, 1.0, 0.0, ofxeasing::quart::easeInOut);

	// 16: Flip (each call flips from the current side)
	motionFlip.getMotionTransform()->startFlip(true, 1.0, 0.0, ofxeasing::quad::easeInOut);

	// 17: ColorGradation
	motionColorGradation.getMotionColor()->startColorGradation(randomColor(), 1.0, ofxeasing::quart::easeOut);

	// 18: FadeInFadeOut (fade in 1 s, hold 1 s, fade out 1 s)
	motionFadeInFadeOut.getMotionColor()->startFadeInFadeOut(0, 255, 1.0, 1.0, 1.0, ofxeasing::quart::easeOut);

	// 19: Parallel (goes back and forth while rotating and growing)
	c = cellCenter(19);
	glm::vec2 left(c.x - 120, c.y);
	glm::vec2 right(c.x + 120, c.y);
	parallelLiner->startMoveLinear(bToggle ? left : right, bToggle ? right : left, 1.2, 0.0, ofxeasing::cubic::easeInOut);
	parallelRotate->startRotate(0.0, 360.0, 0.0, 1.2, ofxeasing::cubic::easeInOut);
	parallelScale->startScale(glm::vec2(1.0, 1.0), glm::vec2(2.0, 2.0), 1.2, 0.0, ofxeasing::cubic::easeInOut);
}

//--------------------------------------------------------------
glm::vec2 ofApp::cellCenter(int cell) const {
	int column = cell % columns;
	int row = cell / columns;
	return glm::vec2(cellWidth * (column + 0.5f), cellHeight * row + 115.0f);
}

//--------------------------------------------------------------
glm::vec2 ofApp::labelPos(int cell) const {
	int column = cell % columns;
	int row = cell / columns;
	return glm::vec2(cellWidth * (column + 0.5f), cellHeight * row + 245.0f);
}

//--------------------------------------------------------------
void ofApp::drawLabels() {
	ofPushStyle();
	ofSetColor(110);
	for (int i = 0; i < (int)names.size(); i++) {
		glm::vec2 p = labelPos(i);
		float width = labelFont.stringWidth(names[i]);
		labelFont.drawString(names[i], p.x - width * 0.5f, p.y);
	}
	// Center of the orbit
	ofDrawCircle(cellCenter(13), 3);
	ofPopStyle();
}

//--------------------------------------------------------------
ofxMotion2D& ofApp::add(ofxMotion2D& motion) {
	motions.push_back(&motion);
	return motion;
}
