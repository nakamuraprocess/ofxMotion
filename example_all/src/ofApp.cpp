#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup(){
	ofSetFrameRate(fps);
	ofSetVerticalSync(true);
	delta = 1.0f / fps;
	ofSetBackgroundColor(255, 255, 255);
	ofSetCircleResolution(48);

	for (int i = 0; i < 6; i++) {
		motionMoveLiner[i].setMotionTransformPtr(new OFX_MOTION_2D::MoveLiner());
		motionMoveLiner[i].setMotionColorPtr(new DefaultColor());
		motionMoveLiner[i].setup(now, ofxMotion2D::DrawMode::RECT, glm::vec2(100, i * 50 + 50), glm::vec2(1.0, 1.0), 25, 25, 0.0f, ofColor(ofRandom(0, 255), ofRandom(0, 255), ofRandom(0, 255)), ofxMotion2D::AnchorMode::ANCHOR_CENTER, 0, true);
	}

	for (int i = 0; i < 6; i++) {
		motionMoveCurve[i].setMotionTransformPtr(new OFX_MOTION_2D::MoveCurve());
		motionMoveCurve[i].setMotionColorPtr(new DefaultColor());
		motionMoveCurve[i].setup(now, ofxMotion2D::DrawMode::CIRCLE, glm::vec2(100, i * 50 + 50), glm::vec2(1.0, 1.0), 10, 10, 0.0f, ofColor(ofRandom(0, 255), ofRandom(0, 255), ofRandom(0, 255)), ofxMotion2D::AnchorMode::ANCHOR_CENTER, 0, true);
	}

	motionColor.setMotionTransformPtr(new OFX_MOTION_2D::DefaultTransform());
	motionColor.setMotionColorPtr(new ColorGradation());
	motionColor.setup(now, ofxMotion2D::DrawMode::RECT, glm::vec2(560, 37), glm::vec2(1.0, 1.0), 15, 275, 0.0f, ofColor(ofRandom(0, 255), ofRandom(0, 255), ofRandom(0, 255)), ofxMotion2D::AnchorMode::ANCHOR_TOP_LEFT, 0, true);

	for (int i = 0; i < 5; i++) {
		motionSignedNoise[i].setMotionTransformPtr(new OFX_MOTION_2D::SineWaveNoise());
		motionSignedNoise[i].setMotionColorPtr(new DefaultColor());
		motionSignedNoise[i].setup(now, ofxMotion2D::DrawMode::RECT, glm::vec2(ofRandom(0, 5), ofRandom(0, 5)), glm::vec2(1.0, 1.0), 100, 10, 0.0f, ofColor(ofRandom(0, 255), ofRandom(0, 255), ofRandom(0, 255)), ofxMotion2D::AnchorMode::ANCHOR_CENTER);
		motionSignedNoise[i].getMotionTransform()->startSineWaveNoise(glm::vec2(275, 275), 0.425, glm::vec2(960, 200), 9999.0, 0.0, ofxeasing::linear::easeNone);
	}

	for (int i = 0; i < 3; i++) {
		motionRotate[i].setMotionTransformPtr(new OFX_MOTION_2D::Rotate());
		motionRotate[i].setMotionColorPtr(new DefaultColor());
		motionRotate[i].setup(now, ofxMotion2D::DrawMode::RECT, glm::vec2(1550, 170), glm::vec2(1.0, 1.0), 250, 10, 0.0f, ofColor(ofRandom(0, 255), ofRandom(0, 255), ofRandom(0, 255)), ofxMotion2D::AnchorMode::ANCHOR_CENTER, 0, true);
	}

	motionRotate[3].setMotionTransformPtr(new OFX_MOTION_2D::Rotate());
	motionRotate[3].setMotionColorPtr(new DefaultColor());
	motionRotate[3].setup(now, ofxMotion2D::DrawMode::TRIANGLE, glm::vec2(1550, 170), glm::vec2(1.0, 1.0), 30, 30, ofRandom(0.1, 180.0), ofColor(ofRandom(0, 255), ofRandom(0, 255), ofRandom(0, 255)), ofxMotion2D::AnchorMode::ANCHOR_TOP_LEFT, 0, true);

	motionRotate[4].setMotionTransformPtr(new OFX_MOTION_2D::Rotate());
	motionRotate[4].setMotionColorPtr(new DefaultColor());
	motionRotate[4].setup(now, ofxMotion2D::DrawMode::TRIANGLE, glm::vec2(1550, 170), glm::vec2(1.0, 1.0), 22, 22, ofRandom(0.1, 180.0), ofColor(ofRandom(0, 255), ofRandom(0, 255), ofRandom(0, 255)), ofxMotion2D::AnchorMode::ANCHOR_TOP_LEFT, 0, true);

	motionScale[0].setMotionTransformPtr(new OFX_MOTION_2D::Scale());
	motionScale[1].setMotionTransformPtr(new OFX_MOTION_2D::Bounce());
	motionScale[2].setMotionTransformPtr(new OFX_MOTION_2D::Bounce());
	for (int i = 0; i < 3; i++) {
		motionScale[i].setMotionColorPtr(new DefaultColor());
	}
	motionScale[0].setup(now, ofxMotion2D::DrawMode::CIRCLE, glm::vec2(300, 600), glm::vec2(1.0, 1.0), 99, 34, 0.0f, ofColor(ofRandom(0, 255), ofRandom(0, 255), ofRandom(0, 255)), ofxMotion2D::AnchorMode::ANCHOR_CENTER, 0, true);
	motionScale[1].setup(now, ofxMotion2D::DrawMode::CIRCLE, glm::vec2(300, 600), glm::vec2(1.0, 1.0), 100, 50, 0.0f, ofColor(ofRandom(0, 255), ofRandom(0, 255), ofRandom(0, 255)), ofxMotion2D::AnchorMode::ANCHOR_CENTER, 0, true);
	motionScale[2].setup(now, ofxMotion2D::DrawMode::CIRCLE, glm::vec2(300, 600), glm::vec2(1.0, 1.0), 60, 30, 0.0f, ofColor(ofRandom(0, 255), ofRandom(0, 255), ofRandom(0, 255)), ofxMotion2D::AnchorMode::ANCHOR_CENTER, 0, true);

	for (int i = 0; i < 10; i++) {
		motionMoveRadial[i].setMotionTransformPtr(new OFX_MOTION_2D::MoveRadial());
		motionMoveRadial[i].setMotionColorPtr(new DefaultColor());
		motionMoveRadial[i].setup(now, ofxMotion2D::DrawMode::CIRCLE, glm::vec2(300, 600), glm::vec2(1.0, 1.0), 14, 14, 0.0f, ofColor(ofRandom(0, 255), ofRandom(0, 255), ofRandom(0, 255)), ofxMotion2D::AnchorMode::ANCHOR_CENTER, 0, false);
	}

	image.load("ofLogo.png");
	motionImage.setMotionTransformPtr(new OFX_MOTION_2D::DefaultTransform());
	motionImage.setMotionColorPtr(new FadeInFadeOut());
	motionImage.setup(now, ofxMotion2D::DrawMode::IMAGE, &image, glm::vec2(960, 600), glm::vec2(1.0, 1.0), image.getWidth() * 0.3, image.getHeight() * 0.3, 0.0f, ofxMotion2D::AnchorMode::ANCHOR_CENTER);

	font.load("NotoSansCJKjp-Regular.otf", 20);
	for (int i = 0; i < 10; i++) {
		motionText[i].setMotionTransformPtr(new OFX_MOTION_2D::MoveCircle());
		motionText[i].setMotionColorPtr(new DefaultColor());
		string text = ofToString(100001 + i);
		motionText[i].setup(now, ofxMotion2D::DrawMode::TEXT, &font, text, glm::vec2(1550, 600), glm::vec2(1.0, 1.0), 0.0, ofColor(65, 56, 56, 200), ofxMotion2D::AnchorMode::ANCHOR_CENTER, 0, true);
		float radian = (TWO_PI / 10) * i;
		motionText[i].getMotionTransform()->startMoveCircle(radian, glm::vec2(100, 150), 3.0, 0.0, ofxeasing::cubic::easeOut);
	}

	setupNewMotions();
}

//--------------------------------------------------------------
void ofApp::update(){
	now += delta;
	timer(now);

	for (int i = 0; i < 6; i++) {
		motionMoveLiner[i].update(now);
	}
	for (int i = 0; i < 6; i++) {
		motionMoveCurve[i].update(now);
	}
	motionColor.update(now);
	for (int i = 0; i < 5; i++) {
		motionSignedNoise[i].update(now);
	}
	for (int i = 0; i < 5; i++) {
		motionRotate[i].update(now);
	}
	for (int i = 0; i < 3; i++) {
		motionScale[i].update(now);
	}
	for (int i = 0; i < 10; i++) {
		motionMoveRadial[i].update(now);
	}
	motionImage.update(now);
	for (int i = 0; i < 10; i++) {
		motionText[i].update(now);
	}
	for (auto* m : newMotions) {
		m->update(now);
	}

	for (int i = 0; i < 10; i++) {
		if (motionText[i].getStateMotionTransform() == MotionTransform2D::MotionState::DONE) {
			float radian = (TWO_PI / 10) * i;
			motionText[i].getMotionTransform()->startMoveCircle(radian, glm::vec2(100, 150), 3.0, 0.0, ofxeasing::cubic::easeOut);
		}
	}
}

//--------------------------------------------------------------
void ofApp::draw(){
	for (int i = 0; i < 6; i++) {
		motionMoveLiner[i].draw();
	}
	for (int i = 0; i < 6; i++) {
		motionMoveCurve[i].draw();
	}
	motionColor.draw();
	for (int i = 0; i < 5; i++) {
		motionSignedNoise[i].draw();
	}
	for (int i = 0; i < 5; i++) {
		motionRotate[i].draw();
	}
	for (int i = 0; i < 3; i++) {
		motionScale[i].draw();
	}
	for (int i = 0; i < 10; i++) {
		motionMoveRadial[i].draw();
	}
	motionImage.draw();
	for (int i = 0; i < 10; i++) {
		motionText[i].draw();
	}

	drawNewMotionLabels();
	for (auto* m : newMotions) {
		m->draw();
	}
}

//--------------------------------------------------------------
void ofApp::timer(float now) {
	float timer = now - timerLapTime;
	if (timer >= timerSleepTime) {
		timerLapTime = now;

		motionMoveLiner[0].getMotionTransform()->startMoveLiner(glm::vec2(100, 50), glm::vec2(500, 50), 1.0, 0, ofxeasing::quart::easeOut);
		motionMoveLiner[1].getMotionTransform()->startMoveLiner(glm::vec2(100, 100), glm::vec2(500, 100), 1.0, 0, ofxeasing::quad::easeOut);
		motionMoveLiner[2].getMotionTransform()->startMoveLiner(glm::vec2(100, 150), glm::vec2(500, 150), 1.0, 0, ofxeasing::linear::easeNone);
		motionMoveLiner[3].getMotionTransform()->startMoveLiner(glm::vec2(100, 200), glm::vec2(500, 200), 1.0, 0, ofxeasing::quart::easeIn);
		motionMoveLiner[4].getMotionTransform()->startMoveLiner(glm::vec2(100, 250), glm::vec2(500, 250), 1.0, 0, ofxeasing::exp::easeIn);
		motionMoveLiner[5].getMotionTransform()->startMoveLiner(glm::vec2(100, 300), glm::vec2(500, 300), 1.0, 0, ofxeasing::back::easeIn);

		motionMoveCurve[0].getMotionTransform()->startMoveCurve(glm::vec2(100, 50), glm::vec2(500, 50), -100, 1.0, 0, ofxeasing::quart::easeOut);
		motionMoveCurve[1].getMotionTransform()->startMoveCurve(glm::vec2(100, 100), glm::vec2(500, 100), -100, 1.0, 0, ofxeasing::quad::easeOut);
		motionMoveCurve[2].getMotionTransform()->startMoveCurve(glm::vec2(100, 150), glm::vec2(500, 150), -100, 1.0, 0, ofxeasing::linear::easeNone);
		motionMoveCurve[3].getMotionTransform()->startMoveCurve(glm::vec2(100, 200), glm::vec2(500, 200), 100, 1.0, 0, ofxeasing::quart::easeIn);
		motionMoveCurve[4].getMotionTransform()->startMoveCurve(glm::vec2(100, 250), glm::vec2(500, 250), 100, 1.0, 0, ofxeasing::exp::easeIn);
		motionMoveCurve[5].getMotionTransform()->startMoveCurve(glm::vec2(100, 300), glm::vec2(500, 300), 100, 1.0, 0, ofxeasing::back::easeIn);

		motionColor.getMotionColor()->startColorGradation(ofColor(ofRandom(0, 255), ofRandom(0, 255), ofRandom(0, 255)), 1.0, ofxeasing::quart::easeOut);

		motionRotate[0].getMotionTransform()->startRotate(5.0, 0.0, 0.5, ofxeasing::quart::easeOut);
		motionRotate[1].getMotionTransform()->startRotate(30.0, 0.0, 0.5, ofxeasing::quart::easeOut);
		motionRotate[2].getMotionTransform()->startRotate(30.0, 0.0, 3.0, ofxeasing::linear::easeNone);
		motionRotate[3].getMotionTransform()->startRotate(180.0, 90.0, 3.0, ofxeasing::linear::easeNone);
		motionRotate[4].getMotionTransform()->startRotate(45.0, 140.0, 3.0, ofxeasing::linear::easeNone);

		motionScale[0].getMotionTransform()->startScale(glm::vec2(1.0, 1.0), glm::vec2(4.0, 4.0), 0.5, 0.0, ofxeasing::quart::easeOut);
		motionScale[1].getMotionTransform()->startBounce();
		motionScale[2].getMotionTransform()->startBounce();

		for (int i = 0; i < 10; i++) {
			float radian = (TWO_PI / 10) * i;
			motionMoveRadial[i].getMotionTransform()->startMoveRadial(radian, glm::vec2(0, 0), glm::vec2(160, 160), 1.5, 0.1 * i, ofxeasing::quart::easeOut);
		}

		motionImage.getMotionColor()->startFadeInFadeOut(0, 255, 1.0, 1.0, 1.0, ofxeasing::quart::easeOut);

		startNewMotions();
	}
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key){
	
}

//--------------------------------------------------------------
void ofApp::keyReleased(int key){

}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y ){

}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y){

}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y){

}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h){

}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg){

}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo){ 

}

//==============================================================
// Samples of the newer motions (bottom row)
//
// The bottom row is divided into 10 cells of 192 px.
// Each sample restarts every 3 seconds from timer(), like the other samples.
//==============================================================

namespace {
	const float rowY = 950.0f;
	const float cellWidth = 192.0f;
	const char* newMotionNames[] = {
		"Oscillate", "Shake", "Spring", "Projectile", "Spiral",
		"Path", "Orbit", "Skew", "Flip", "Parallel"
	};

	float cellX(int cell) {
		return cellWidth * 0.5f + cellWidth * cell;
	}

	ofColor randomColor() {
		return ofColor(ofRandom(0, 255), ofRandom(0, 255), ofRandom(0, 255));
	}
}

//--------------------------------------------------------------
void ofApp::setupNewMotions() {
	using DM = ofxMotion2D::DrawMode;
	using AM = ofxMotion2D::AnchorMode;

	// 0: Oscillate (a swinging bar and a beating circle)
	motionOscillate[0].setMotionTransform(std::make_unique<OFX_MOTION_2D::Oscillate>());
	motionOscillate[0].setMotionColor(std::make_unique<DefaultColor>());
	motionOscillate[0].setup(now, DM::RECT, glm::vec2(cellX(0) - 40, rowY), glm::vec2(1.0, 1.0), 12, 100, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);
	motionOscillate[1].setMotionTransform(std::make_unique<OFX_MOTION_2D::Oscillate>());
	motionOscillate[1].setMotionColor(std::make_unique<DefaultColor>());
	motionOscillate[1].setup(now, DM::CIRCLE, glm::vec2(cellX(0) + 45, rowY), glm::vec2(1.0, 1.0), 40, 40, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);

	// 1: Shake
	motionShake.setMotionTransform(std::make_unique<OFX_MOTION_2D::Shake>());
	motionShake.setMotionColor(std::make_unique<DefaultColor>());
	motionShake.setup(now, DM::RECT, glm::vec2(cellX(1), rowY), glm::vec2(1.0, 1.0), 60, 60, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);

	// 2: Spring
	motionSpring.setMotionTransform(std::make_unique<OFX_MOTION_2D::Spring>());
	motionSpring.setMotionColor(std::make_unique<DefaultColor>());
	motionSpring.setup(now, DM::CIRCLE, glm::vec2(cellX(2), rowY - 60), glm::vec2(1.0, 1.0), 30, 30, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);

	// 3: Projectile
	motionProjectile.setMotionTransform(std::make_unique<OFX_MOTION_2D::Projectile>());
	motionProjectile.setMotionColor(std::make_unique<DefaultColor>());
	motionProjectile.setup(now, DM::RECT, glm::vec2(cellX(3) - 66, rowY + 60), glm::vec2(1.0, 1.0), 28, 10, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);

	// 4: Spiral
	ofColor spiralColor = randomColor();
	for (int i = 0; i < 8; i++) {
		motionSpiral[i].setMotionTransform(std::make_unique<OFX_MOTION_2D::Spiral>());
		motionSpiral[i].setMotionColor(std::make_unique<DefaultColor>());
		motionSpiral[i].setup(now, DM::CIRCLE, glm::vec2(cellX(4), rowY), glm::vec2(1.0, 1.0), 12, 12, 0.0f, spiralColor, AM::ANCHOR_CENTER, 0, true);
	}

	// 5: Path
	motionPath.setMotionTransform(std::make_unique<OFX_MOTION_2D::Path>());
	motionPath.setMotionColor(std::make_unique<DefaultColor>());
	motionPath.setup(now, DM::RECT, glm::vec2(cellX(5) - 70, rowY - 60), glm::vec2(1.0, 1.0), 24, 10, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);

	// 6: Orbit (three squares at different radii)
	for (int i = 0; i < 3; i++) {
		motionOrbit[i].setMotionTransform(std::make_unique<OFX_MOTION_2D::Orbit>());
		motionOrbit[i].setMotionColor(std::make_unique<DefaultColor>());
		motionOrbit[i].setup(now, DM::RECT, glm::vec2(cellX(6) + 35 + 25 * i, rowY), glm::vec2(1.0, 1.0), 16, 16, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);
	}

	// 7: Skew
	motionSkew.setMotionTransform(std::make_unique<OFX_MOTION_2D::Skew>());
	motionSkew.setMotionColor(std::make_unique<DefaultColor>());
	motionSkew.setup(now, DM::RECT, glm::vec2(cellX(7), rowY), glm::vec2(1.0, 1.0), 80, 80, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);

	// 8: Flip (the image makes the flipping easy to see)
	float flipWidth = 140;
	float flipHeight = image.getHeight() * flipWidth / image.getWidth();
	motionFlip.setMotionTransform(std::make_unique<OFX_MOTION_2D::Flip>());
	motionFlip.setMotionColor(std::make_unique<DefaultColor>());
	motionFlip.setup(now, DM::IMAGE, &image, glm::vec2(cellX(8), rowY), glm::vec2(1.0, 1.0), flipWidth, flipHeight, 0.0f, AM::ANCHOR_CENTER, 0, true);

	// 9: Parallel (MoveLiner + Rotate + Scale at the same time)
	auto parallel = std::make_unique<OFX_MOTION_2D::Parallel>();
	parallelLiner = parallel->add(std::make_unique<OFX_MOTION_2D::MoveLiner>());
	parallelRotate = parallel->add(std::make_unique<OFX_MOTION_2D::Rotate>());
	parallelScale = parallel->add(std::make_unique<OFX_MOTION_2D::Scale>());
	motionParallel.setMotionTransform(std::move(parallel));
	motionParallel.setMotionColor(std::make_unique<DefaultColor>());
	motionParallel.setup(now, DM::RECT, glm::vec2(cellX(9) - 60, rowY), glm::vec2(1.0, 1.0), 30, 30, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);

	newMotions = { &motionOscillate[0], &motionOscillate[1], &motionShake, &motionSpring, &motionProjectile };
	for (auto& m : motionSpiral) newMotions.push_back(&m);
	newMotions.push_back(&motionPath);
	for (auto& m : motionOrbit) newMotions.push_back(&m);
	newMotions.push_back(&motionSkew);
	newMotions.push_back(&motionFlip);
	newMotions.push_back(&motionParallel);
}

//--------------------------------------------------------------
void ofApp::startNewMotions() {
	bToggle = !bToggle;

	// 0: Oscillate (the swing fades out, the beat keeps the same size)
	motionOscillate[0].getMotionTransform()->startOscillate(MotionTransform2D::OSCILLATE_ROTATION, glm::vec2(40, 0), glm::vec2(0, 0), 1.0, 2.0, 0.0, ofxeasing::linear::easeNone);
	motionOscillate[1].getMotionTransform()->startOscillate(MotionTransform2D::OSCILLATE_SCALE, glm::vec2(0.4, 0.4), 2.0, 2.0, 0.0, ofxeasing::linear::easeNone);

	// 1: Shake
	motionShake.getMotionTransform()->startShake(glm::vec2(20, 20), 25.0, 0.8, 0.0, ofxeasing::quad::easeOut);

	// 2: Spring (moves up and down alternately)
	float springY = bToggle ? rowY + 60 : rowY - 60;
	motionSpring.getMotionTransform()->startSpring(glm::vec2(cellX(2), springY), 200.0, 10.0, 0.0);

	// 3: Projectile (thrown from the same position every time)
	motionProjectile.setPos(glm::vec2(cellX(3) - 66, rowY + 60));
	motionProjectile.getMotionTransform()->startProjectile(glm::vec2(120, -500), glm::vec2(0, 900), true, 1.1, 0.0);

	// 4: Spiral
	for (int i = 0; i < 8; i++) {
		float radian = TWO_PI / 8 * i;
		motionSpiral[i].getMotionTransform()->startSpiral(glm::vec2(cellX(4), rowY), radian, 1.0, glm::vec2(0, 0), glm::vec2(80, 80), 1.5, 0.05 * i, ofxeasing::quad::easeOut);
	}

	// 5: Path (a smooth Z shape, facing the direction of travel)
	float x = cellX(5);
	std::vector<glm::vec2> points = {
		glm::vec2(x - 70, rowY - 60), glm::vec2(x + 70, rowY - 60),
		glm::vec2(x - 70, rowY + 60), glm::vec2(x + 70, rowY + 60)
	};
	motionPath.getMotionTransform()->startPath(points, true, true, 2.0, 0.0, ofxeasing::cubic::easeInOut);

	// 6: Orbit (alternate directions, each square turns with its orbit)
	for (int i = 0; i < 3; i++) {
		float sweep = (i % 2 == 0) ? 360.0f : -360.0f;
		motionOrbit[i].getMotionTransform()->startOrbit(glm::vec2(cellX(6), rowY), sweep, true, 2.0, 0.0, ofxeasing::cubic::easeInOut);
	}

	// 7: Skew (slants left and right alternately)
	glm::vec2 skewFrom = bToggle ? glm::vec2(-30, 0) : glm::vec2(30, 0);
	motionSkew.getMotionTransform()->startSkew(skewFrom, -skewFrom, 1.0, 0.0, ofxeasing::quart::easeInOut);

	// 8: Flip (each call flips from the current side)
	motionFlip.getMotionTransform()->startFlip(true, 1.0, 0.0, ofxeasing::quad::easeInOut);

	// 9: Parallel (goes back and forth while rotating and growing)
	glm::vec2 left(cellX(9) - 60, rowY);
	glm::vec2 right(cellX(9) + 60, rowY);
	parallelLiner->startMoveLiner(bToggle ? left : right, bToggle ? right : left, 1.2, 0.0, ofxeasing::cubic::easeInOut);
	parallelRotate->startRotate(0.0, 360.0, 0.0, 1.2, ofxeasing::cubic::easeInOut);
	parallelScale->startScale(glm::vec2(1.0, 1.0), glm::vec2(2.0, 2.0), 1.2, 0.0, ofxeasing::cubic::easeInOut);
}

//--------------------------------------------------------------
void ofApp::drawNewMotionLabels() {
	ofPushStyle();
	ofSetColor(220);
	ofDrawLine(0, rowY - 120, ofGetWidth(), rowY - 120);
	ofSetColor(120);
	for (int i = 0; i < 10; i++) {
		std::string name = newMotionNames[i];
		ofDrawBitmapString(name, cellX(i) - name.size() * 4, rowY + 115);
	}
	// Center of the orbit
	ofDrawCircle(cellX(6), rowY, 3);
	ofPopStyle();
}
