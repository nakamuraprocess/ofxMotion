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
	labelFont.load("NotoSansCJKjp-Regular.otf", 15);

	names.resize(CELL_MAX);
	names[CELL_MOVE_LINEAR] = "MoveLinear";
	names[CELL_MOVE_CURVE] = "MoveCurve";
	names[CELL_MOVE_CIRCLE] = "MoveCircle";
	names[CELL_MOVE_RADIAL] = "MoveRadial";
	names[CELL_SPIRAL] = "Spiral";
	names[CELL_PATH] = "Path";
	names[CELL_ORBIT] = "Orbit";
	names[CELL_PROJECTILE] = "Projectile";
	names[CELL_SPRING] = "Spring";
	names[CELL_BOUNCE] = "Bounce";
	names[CELL_SHAKE] = "Shake";
	names[CELL_SINE_WAVE_NOISE] = "SineWaveNoise";
	names[CELL_ROTATE] = "Rotate";
	names[CELL_SCALE] = "Scale";
	names[CELL_OSCILLATE] = "Oscillate";
	names[CELL_SKEW] = "Skew";
	names[CELL_FLIP] = "Flip";
	names[CELL_PARALLEL] = "Parallel";
	names[CELL_COLOR_GRADATION] = "ColorGradation";
	names[CELL_COLOR_SPACE] = "ColorSpace (RGB / HSB)";
	names[CELL_MULTI_GRADATION] = "MultiGradation";
	names[CELL_HUE_CYCLE] = "HueCycle";
	names[CELL_BRIGHTNESS] = "Brightness";
	names[CELL_SATURATION] = "Saturation";
	names[CELL_FADE_IN_FADE_OUT] = "FadeInFadeOut";
	names[CELL_BLINK] = "Blink";
	names[CELL_FLASH] = "Flash";
	names[CELL_PULSE] = "Pulse";
	names[CELL_FLICKER] = "Flicker";
	names[CELL_TINT] = "Tint";

	glm::vec2 c;
	glm::vec2 one(1.0, 1.0);

	// MoveLinear (one easing per row)
	c = cellCenter(CELL_MOVE_LINEAR);
	for (int i = 0; i < (int)motionMoveLinear.size(); i++) {
		auto& m = add(motionMoveLinear[i]);
		m.setMotionTransform(std::make_unique<OFX_MOTION_2D::MoveLinear>());
		m.setMotionColor(std::make_unique<DefaultColor>());
		m.setup(now, DM::RECT, glm::vec2(c.x - 140, c.y - 75 + 30 * i), one, 16, 16, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);
	}

	// MoveCurve (different bulges and easings)
	c = cellCenter(CELL_MOVE_CURVE);
	for (int i = 0; i < (int)motionMoveCurve.size(); i++) {
		auto& m = add(motionMoveCurve[i]);
		m.setMotionTransform(std::make_unique<OFX_MOTION_2D::MoveCurve>());
		m.setMotionColor(std::make_unique<DefaultColor>());
		m.setup(now, DM::CIRCLE, glm::vec2(c.x - 140, c.y), one, 14, 14, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);
	}

	// MoveCircle (text moving along an ellipse)
	c = cellCenter(CELL_MOVE_CIRCLE);
	for (int i = 0; i < (int)motionMoveCircle.size(); i++) {
		auto& m = add(motionMoveCircle[i]);
		m.setMotionTransform(std::make_unique<OFX_MOTION_2D::MoveCircle>());
		m.setMotionColor(std::make_unique<DefaultColor>());
		m.setup(now, DM::TEXT, &font, ofToString(i), c, one, 0.0f, ofColor(65, 56, 56, 220), AM::ANCHOR_CENTER, 0, true);
	}

	// MoveRadial
	c = cellCenter(CELL_MOVE_RADIAL);
	for (int i = 0; i < (int)motionMoveRadial.size(); i++) {
		auto& m = add(motionMoveRadial[i]);
		m.setMotionTransform(std::make_unique<OFX_MOTION_2D::MoveRadial>());
		m.setMotionColor(std::make_unique<DefaultColor>());
		m.setup(now, DM::CIRCLE, c, one, 14, 14, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, false);
	}

	// Spiral
	c = cellCenter(CELL_SPIRAL);
	ofColor spiralColor = randomColor();
	for (int i = 0; i < (int)motionSpiral.size(); i++) {
		auto& m = add(motionSpiral[i]);
		m.setMotionTransform(std::make_unique<OFX_MOTION_2D::Spiral>());
		m.setMotionColor(std::make_unique<DefaultColor>());
		m.setup(now, DM::CIRCLE, c, one, 12, 12, 0.0f, spiralColor, AM::ANCHOR_CENTER, 0, true);
	}

	// Rotate (three bars and a triangle rotating around an offset anchor)
	c = cellCenter(CELL_ROTATE);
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

	// Scale
	c = cellCenter(CELL_SCALE);
	add(motionScale);
	motionScale.setMotionTransform(std::make_unique<OFX_MOTION_2D::Scale>());
	motionScale.setMotionColor(std::make_unique<DefaultColor>());
	motionScale.setup(now, DM::CIRCLE, c, one, 40, 40, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);

	// Bounce
	c = cellCenter(CELL_BOUNCE);
	for (int i = 0; i < (int)motionBounce.size(); i++) {
		auto& m = add(motionBounce[i]);
		m.setMotionTransform(std::make_unique<OFX_MOTION_2D::Bounce>());
		m.setMotionColor(std::make_unique<DefaultColor>());
		m.setup(now, DM::CIRCLE, glm::vec2(c.x - 100 + 100 * i, c.y + 70), one, 40, 40, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);
	}

	// Oscillate (a swinging bar and a beating circle)
	c = cellCenter(CELL_OSCILLATE);
	for (int i = 0; i < (int)motionOscillate.size(); i++) {
		auto& m = add(motionOscillate[i]);
		m.setMotionTransform(std::make_unique<OFX_MOTION_2D::Oscillate>());
		m.setMotionColor(std::make_unique<DefaultColor>());
	}
	motionOscillate[0].setup(now, DM::RECT, glm::vec2(c.x - 60, c.y), one, 12, 120, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);
	motionOscillate[1].setup(now, DM::CIRCLE, glm::vec2(c.x + 60, c.y), one, 50, 50, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);

	// Shake
	c = cellCenter(CELL_SHAKE);
	add(motionShake);
	motionShake.setMotionTransform(std::make_unique<OFX_MOTION_2D::Shake>());
	motionShake.setMotionColor(std::make_unique<DefaultColor>());
	motionShake.setup(now, DM::RECT, c, one, 70, 70, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);

	// Spring
	c = cellCenter(CELL_SPRING);
	add(motionSpring);
	motionSpring.setMotionTransform(std::make_unique<OFX_MOTION_2D::Spring>());
	motionSpring.setMotionColor(std::make_unique<DefaultColor>());
	motionSpring.setup(now, DM::CIRCLE, glm::vec2(c.x, c.y - 60), one, 30, 30, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);

	// Projectile
	c = cellCenter(CELL_PROJECTILE);
	add(motionProjectile);
	motionProjectile.setMotionTransform(std::make_unique<OFX_MOTION_2D::Projectile>());
	motionProjectile.setMotionColor(std::make_unique<DefaultColor>());
	motionProjectile.setup(now, DM::RECT, glm::vec2(c.x - 120, c.y + 50), one, 28, 10, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);

	// Path
	c = cellCenter(CELL_PATH);
	add(motionPath);
	motionPath.setMotionTransform(std::make_unique<OFX_MOTION_2D::Path>());
	motionPath.setMotionColor(std::make_unique<DefaultColor>());
	motionPath.setup(now, DM::RECT, glm::vec2(c.x - 120, c.y - 70), one, 24, 10, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);

	// Orbit (three squares at different radii)
	c = cellCenter(CELL_ORBIT);
	for (int i = 0; i < (int)motionOrbit.size(); i++) {
		auto& m = add(motionOrbit[i]);
		m.setMotionTransform(std::make_unique<OFX_MOTION_2D::Orbit>());
		m.setMotionColor(std::make_unique<DefaultColor>());
		m.setup(now, DM::RECT, glm::vec2(c.x + 35 + 25 * i, c.y), one, 16, 16, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);
	}

	// SineWaveNoise (keeps wandering; the setup position is the noise seed)
	c = cellCenter(CELL_SINE_WAVE_NOISE);
	for (int i = 0; i < (int)motionSineWaveNoise.size(); i++) {
		auto& m = add(motionSineWaveNoise[i]);
		m.setMotionTransform(std::make_unique<OFX_MOTION_2D::SineWaveNoise>());
		m.setMotionColor(std::make_unique<DefaultColor>());
		m.setup(now, DM::RECT, glm::vec2(ofRandom(0, 5), ofRandom(0, 5)), one, 60, 6, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);
		m.getMotionTransform()->startSineWaveNoise(glm::vec2(130, 80), 0.425, c, 9999.0, 0.0, ofxeasing::linear::easeNone);
	}

	// Skew
	c = cellCenter(CELL_SKEW);
	add(motionSkew);
	motionSkew.setMotionTransform(std::make_unique<OFX_MOTION_2D::Skew>());
	motionSkew.setMotionColor(std::make_unique<DefaultColor>());
	motionSkew.setup(now, DM::RECT, c, one, 90, 90, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);

	// Flip (the image makes the flipping easy to see)
	c = cellCenter(CELL_FLIP);
	float imageWidth = 200;
	float imageHeight = image.getHeight() * imageWidth / image.getWidth();
	add(motionFlip);
	motionFlip.setMotionTransform(std::make_unique<OFX_MOTION_2D::Flip>());
	motionFlip.setMotionColor(std::make_unique<DefaultColor>());
	motionFlip.setup(now, DM::IMAGE, &image, c, one, imageWidth, imageHeight, 0.0f, AM::ANCHOR_CENTER, 0, true);

	// ColorGradation
	c = cellCenter(CELL_COLOR_GRADATION);
	add(motionColorGradation);
	motionColorGradation.setMotionTransform(std::make_unique<OFX_MOTION_2D::DefaultTransform>());
	motionColorGradation.setMotionColor(std::make_unique<ColorGradation>());
	motionColorGradation.setup(now, DM::RECT, c, one, 220, 120, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);

	// FadeInFadeOut
	c = cellCenter(CELL_FADE_IN_FADE_OUT);
	add(motionFadeInFadeOut);
	motionFadeInFadeOut.setMotionTransform(std::make_unique<OFX_MOTION_2D::DefaultTransform>());
	motionFadeInFadeOut.setMotionColor(std::make_unique<FadeInFadeOut>());
	motionFadeInFadeOut.setup(now, DM::IMAGE, &image, c, one, imageWidth, imageHeight, 0.0f, AM::ANCHOR_CENTER);

	// Parallel (MoveLinear + Rotate + Scale at the same time)
	c = cellCenter(CELL_PARALLEL);
	auto parallel = std::make_unique<OFX_MOTION_2D::Parallel>();
	parallelLinear = parallel->add(std::make_unique<OFX_MOTION_2D::MoveLinear>());
	parallelRotate = parallel->add(std::make_unique<OFX_MOTION_2D::Rotate>());
	parallelScale = parallel->add(std::make_unique<OFX_MOTION_2D::Scale>());
	add(motionParallel);
	motionParallel.setMotionTransform(std::move(parallel));
	motionParallel.setMotionColor(std::make_unique<DefaultColor>());
	motionParallel.setup(now, DM::RECT, glm::vec2(c.x - 120, c.y), one, 30, 30, 0.0f, randomColor(), AM::ANCHOR_CENTER, 0, true);

	// ColorSpace (left: RGB, right: HSB, both from red to green)
	c = cellCenter(CELL_COLOR_SPACE);
	for (int i = 0; i < (int)motionColorSpace.size(); i++) {
		auto& m = add(motionColorSpace[i]);
		m.setMotionTransform(std::make_unique<OFX_MOTION_2D::DefaultTransform>());
		m.setMotionColor(std::make_unique<ColorGradation>());
		m.setup(now, DM::RECT, glm::vec2(c.x - 75 + 150 * i, c.y - 10), one, 130, 130, 0.0f, ofColor(255, 0, 0), AM::ANCHOR_CENTER, 0, true);
	}
	motionColorSpace[1].getMotionColor()->setColorSpace(MotionColor::COLOR_SPACE_HSB);

	// Blink
	c = cellCenter(CELL_BLINK);
	add(motionBlink);
	motionBlink.setMotionTransform(std::make_unique<OFX_MOTION_2D::DefaultTransform>());
	motionBlink.setMotionColor(std::make_unique<Blink>());
	motionBlink.setup(now, DM::RECT, c, one, 220, 140, 0.0f, ofColor(250, 190, 40), AM::ANCHOR_CENTER, 0, true);

	// Flash
	c = cellCenter(CELL_FLASH);
	add(motionFlash);
	motionFlash.setMotionTransform(std::make_unique<OFX_MOTION_2D::DefaultTransform>());
	motionFlash.setMotionColor(std::make_unique<Flash>());
	motionFlash.setup(now, DM::RECT, c, one, 220, 140, 0.0f, ofColor(40, 90, 200), AM::ANCHOR_CENTER, 0, true);

	// Pulse
	c = cellCenter(CELL_PULSE);
	add(motionPulse);
	motionPulse.setMotionTransform(std::make_unique<OFX_MOTION_2D::DefaultTransform>());
	motionPulse.setMotionColor(std::make_unique<Pulse>());
	motionPulse.setup(now, DM::RECT, c, one, 220, 140, 0.0f, ofColor(255, 220, 220), AM::ANCHOR_CENTER, 0, true);

	// HueCycle
	c = cellCenter(CELL_HUE_CYCLE);
	add(motionHueCycle);
	motionHueCycle.setMotionTransform(std::make_unique<OFX_MOTION_2D::DefaultTransform>());
	motionHueCycle.setMotionColor(std::make_unique<HueCycle>());
	motionHueCycle.setup(now, DM::RECT, c, one, 220, 140, 0.0f, ofColor(255, 60, 60), AM::ANCHOR_CENTER, 0, true);

	// MultiGradation (interpolated in HSB)
	c = cellCenter(CELL_MULTI_GRADATION);
	add(motionMultiGradation);
	motionMultiGradation.setMotionTransform(std::make_unique<OFX_MOTION_2D::DefaultTransform>());
	motionMultiGradation.setMotionColor(std::make_unique<MultiGradation>());
	motionMultiGradation.setup(now, DM::RECT, c, one, 220, 140, 0.0f, ofColor(40, 60, 140), AM::ANCHOR_CENTER, 0, true);
	motionMultiGradation.getMotionColor()->setColorSpace(MotionColor::COLOR_SPACE_HSB);

	// Flicker (keeps flickering like a candle)
	c = cellCenter(CELL_FLICKER);
	add(motionFlicker);
	motionFlicker.setMotionTransform(std::make_unique<OFX_MOTION_2D::DefaultTransform>());
	motionFlicker.setMotionColor(std::make_unique<Flicker>());
	motionFlicker.setup(now, DM::RECT, c, one, 220, 140, 0.0f, ofColor(255, 150, 40), AM::ANCHOR_CENTER, 0, true);
	motionFlicker.getMotionColor()->startFlicker(0.6, 8.0, false, 9999.0, 0.0);

	// Brightness
	c = cellCenter(CELL_BRIGHTNESS);
	add(motionBrightness);
	motionBrightness.setMotionTransform(std::make_unique<OFX_MOTION_2D::DefaultTransform>());
	motionBrightness.setMotionColor(std::make_unique<Brightness>());
	motionBrightness.setup(now, DM::RECT, c, one, 220, 140, 0.0f, ofColor(230, 60, 120), AM::ANCHOR_CENTER, 0, true);

	// Saturation
	c = cellCenter(CELL_SATURATION);
	add(motionSaturation);
	motionSaturation.setMotionTransform(std::make_unique<OFX_MOTION_2D::DefaultTransform>());
	motionSaturation.setMotionColor(std::make_unique<Saturation>());
	motionSaturation.setup(now, DM::RECT, c, one, 220, 140, 0.0f, ofColor(60, 170, 230), AM::ANCHOR_CENTER, 0, true);

	// Tint (the image is tinted with the color of ColorGradation)
	c = cellCenter(CELL_TINT);
	add(motionTint);
	motionTint.setMotionTransform(std::make_unique<OFX_MOTION_2D::DefaultTransform>());
	motionTint.setMotionColor(std::make_unique<ColorGradation>());
	motionTint.setup(now, DM::IMAGE, &image, c, one, imageWidth, imageHeight, 0.0f, AM::ANCHOR_CENTER, 0, true);
	motionTint.setTint(true);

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

	ofPushMatrix();
	ofTranslate((ofGetWidth() - gridWidth * scale) * 0.5f, (ofGetHeight() - gridHeight * scale) * 0.5f);
	ofScale(scale, scale);
	drawLabels();
	for (auto* m : motions) {
		m->draw();
	}
	ofPopMatrix();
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

	// MoveLinear
	c = cellCenter(CELL_MOVE_LINEAR);
	ofxeasing::function linerEasings[] = {
		ofxeasing::quart::easeOut, ofxeasing::quad::easeOut, ofxeasing::linear::easeNone,
		ofxeasing::quart::easeIn, ofxeasing::exp::easeIn, ofxeasing::back::easeIn
	};
	for (int i = 0; i < (int)motionMoveLinear.size(); i++) {
		float y = c.y - 75 + 30 * i;
		motionMoveLinear[i].getMotionTransform()->startMoveLinear(glm::vec2(c.x - 140, y), glm::vec2(c.x + 140, y), 1.0, 0.0, linerEasings[i]);
	}

	// MoveCurve
	c = cellCenter(CELL_MOVE_CURVE);
	float curveRadius[] = { -80, -40, 40, 80 };
	ofxeasing::function curveEasings[] = {
		ofxeasing::quart::easeOut, ofxeasing::linear::easeNone, ofxeasing::quart::easeIn, ofxeasing::back::easeIn
	};
	for (int i = 0; i < (int)motionMoveCurve.size(); i++) {
		motionMoveCurve[i].getMotionTransform()->startMoveCurve(glm::vec2(c.x - 140, c.y), glm::vec2(c.x + 140, c.y), curveRadius[i], 1.0, 0.0, curveEasings[i]);
	}

	// MoveCircle
	for (int i = 0; i < (int)motionMoveCircle.size(); i++) {
		float radian = TWO_PI / motionMoveCircle.size() * i;
		motionMoveCircle[i].getMotionTransform()->startMoveCircle(radian, glm::vec2(130, 75), 3.0, 0.0, ofxeasing::cubic::easeOut);
	}

	// MoveRadial
	for (int i = 0; i < (int)motionMoveRadial.size(); i++) {
		float radian = TWO_PI / motionMoveRadial.size() * i;
		motionMoveRadial[i].getMotionTransform()->startMoveRadial(radian, glm::vec2(0, 0), glm::vec2(90, 90), 1.5, 0.1 * i, ofxeasing::quart::easeOut);
	}

	// Spiral
	c = cellCenter(CELL_SPIRAL);
	for (int i = 0; i < (int)motionSpiral.size(); i++) {
		float radian = TWO_PI / motionSpiral.size() * i;
		motionSpiral[i].getMotionTransform()->startSpiral(c, radian, 1.0, glm::vec2(0, 0), glm::vec2(90, 90), 1.5, 0.05 * i, ofxeasing::quad::easeOut);
	}

	// Rotate (amount of rotation, anchor offset for the triangle)
	motionRotate[0].getMotionTransform()->startRotate(5.0, 0.0, 0.5, ofxeasing::quart::easeOut);
	motionRotate[1].getMotionTransform()->startRotate(30.0, 0.0, 0.5, ofxeasing::quart::easeOut);
	motionRotate[2].getMotionTransform()->startRotate(30.0, 0.0, 3.0, ofxeasing::linear::easeNone);
	motionRotate[3].getMotionTransform()->startRotate(180.0, 60.0, 3.0, ofxeasing::linear::easeNone);

	// Scale
	motionScale.getMotionTransform()->startScale(glm::vec2(1.0, 1.0), glm::vec2(4.0, 4.0), 0.5, 0.0, ofxeasing::quart::easeOut);

	// Bounce (one after another)
	for (int i = 0; i < (int)motionBounce.size(); i++) {
		motionBounce[i].getMotionTransform()->startBounce(glm::vec2(0, -140), 3, 1.8, 0.15 * i);
	}

	// Oscillate (the swing fades out, the beat keeps the same size)
	motionOscillate[0].getMotionTransform()->startOscillate(MotionTransform2D::OSCILLATE_ROTATION, glm::vec2(40, 0), glm::vec2(0, 0), 1.0, 2.0, 0.0, ofxeasing::linear::easeNone);
	motionOscillate[1].getMotionTransform()->startOscillate(MotionTransform2D::OSCILLATE_SCALE, glm::vec2(0.4, 0.4), 2.0, 2.0, 0.0, ofxeasing::linear::easeNone);

	// Shake
	motionShake.getMotionTransform()->startShake(glm::vec2(20, 20), 25.0, 0.8, 0.0, ofxeasing::quad::easeOut);

	// Spring (moves up and down alternately)
	c = cellCenter(CELL_SPRING);
	float springY = bToggle ? c.y + 60 : c.y - 60;
	motionSpring.getMotionTransform()->startSpring(glm::vec2(c.x, springY), 200.0, 10.0, 0.0);

	// Projectile (thrown from the same position every time)
	c = cellCenter(CELL_PROJECTILE);
	motionProjectile.setPos(glm::vec2(c.x - 120, c.y + 50));
	motionProjectile.getMotionTransform()->startProjectile(glm::vec2(240, -400), glm::vec2(0, 800), true, 1.0, 0.0);

	// Path (a smooth Z shape, facing the direction of travel)
	c = cellCenter(CELL_PATH);
	std::vector<glm::vec2> points = {
		glm::vec2(c.x - 120, c.y - 70), glm::vec2(c.x + 120, c.y - 70),
		glm::vec2(c.x - 120, c.y + 70), glm::vec2(c.x + 120, c.y + 70)
	};
	motionPath.getMotionTransform()->startPath(points, true, true, 2.0, 0.0, ofxeasing::cubic::easeInOut);

	// Orbit (alternate directions, each square turns with its orbit)
	c = cellCenter(CELL_ORBIT);
	for (int i = 0; i < (int)motionOrbit.size(); i++) {
		float sweep = (i % 2 == 0) ? 360.0f : -360.0f;
		motionOrbit[i].getMotionTransform()->startOrbit(c, sweep, true, 2.0, 0.0, ofxeasing::cubic::easeInOut);
	}

	// SineWaveNoise keeps running from setup()

	// Skew (slants left and right alternately)
	glm::vec2 skewFrom = bToggle ? glm::vec2(-30, 0) : glm::vec2(30, 0);
	motionSkew.getMotionTransform()->startSkew(skewFrom, -skewFrom, 1.0, 0.0, ofxeasing::quart::easeInOut);

	// Flip (each call flips from the current side)
	motionFlip.getMotionTransform()->startFlip(true, 1.0, 0.0, ofxeasing::quad::easeInOut);

	// ColorGradation
	motionColorGradation.getMotionColor()->startColorGradation(randomColor(), 1.0, ofxeasing::quart::easeOut);

	// FadeInFadeOut (fade in 1 s, hold 1 s, fade out 1 s)
	motionFadeInFadeOut.getMotionColor()->startFadeInFadeOut(0, 255, 1.0, 1.0, 1.0, ofxeasing::quart::easeOut);

	// Parallel (goes back and forth while rotating and growing)
	c = cellCenter(CELL_PARALLEL);
	glm::vec2 left(c.x - 120, c.y);
	glm::vec2 right(c.x + 120, c.y);
	parallelLinear->startMoveLinear(bToggle ? left : right, bToggle ? right : left, 1.2, 0.0, ofxeasing::cubic::easeInOut);
	parallelRotate->startRotate(0.0, 360.0, 0.0, 1.2, ofxeasing::cubic::easeInOut);
	parallelScale->startScale(glm::vec2(1.0, 1.0), glm::vec2(2.0, 2.0), 1.2, 0.0, ofxeasing::cubic::easeInOut);

	// ColorSpace (red and green alternately; the HSB side goes through yellow)
	ofColor red(255, 0, 0);
	ofColor green(0, 255, 0);
	for (auto& m : motionColorSpace) {
		m.getMotionColor()->startColorGradation(bToggle ? red : green, bToggle ? green : red, 1.5, ofxeasing::linear::easeNone);
	}

	// Blink (hides and shows 4 times in 2 seconds)
	motionBlink.getMotionColor()->startBlink(4, 2.0, 0.0);

	// Flash
	motionFlash.getMotionColor()->startFlash(ofColor(255, 240, 120), 0.8, 0.0, ofxeasing::quad::easeOut);

	// Pulse (one round trip per second)
	motionPulse.getMotionColor()->startPulse(ofColor(220, 30, 60), 1.0, 3.0, 0.0, ofxeasing::sine::easeInOut);

	// HueCycle (one turn in 3 seconds)
	motionHueCycle.getMotionColor()->startHueCycle(1.0, 3.0, 0.0, ofxeasing::linear::easeNone);

	// MultiGradation (night -> sunrise -> day)
	std::vector<ofColor> sky = {
		ofColor(40, 60, 140), ofColor(240, 110, 80), ofColor(255, 200, 90), ofColor(110, 190, 240)
	};
	motionMultiGradation.getMotionColor()->startMultiGradation(sky, 2.4, 0.0, ofxeasing::sine::easeInOut);

	// Flicker keeps running from setup()

	// Brightness (darker and brighter alternately)
	motionBrightness.getMotionColor()->startBrightness(bToggle ? 230 : 40, bToggle ? 40 : 230, 1.5, 0.0, ofxeasing::cubic::easeInOut);

	// Saturation (grey and vivid alternately)
	motionSaturation.getMotionColor()->startSaturation(bToggle ? 200 : 0, bToggle ? 0 : 200, 1.5, 0.0, ofxeasing::cubic::easeInOut);

	// Tint (from white to a random color)
	motionTint.getMotionColor()->startColorGradation(ofColor(255), randomColor(), 1.5, ofxeasing::quart::easeOut);
}

//--------------------------------------------------------------
glm::vec2 ofApp::cellCenter(Cell cell) const {
	int column = cell % columns;
	int row = cell / columns;
	return glm::vec2(cellWidth * (column + 0.5f), cellHeight * row + 115.0f);
}

//--------------------------------------------------------------
glm::vec2 ofApp::labelPos(Cell cell) const {
	int column = cell % columns;
	int row = cell / columns;
	return glm::vec2(cellWidth * (column + 0.5f), cellHeight * row + 245.0f);
}

//--------------------------------------------------------------
void ofApp::drawLabels() {
	ofPushStyle();
	ofSetColor(110);
	for (int i = 0; i < CELL_MAX; i++) {
		glm::vec2 p = labelPos(Cell(i));
		float width = labelFont.stringWidth(names[i]);
		labelFont.drawString(names[i], p.x - width * 0.5f, p.y);
	}
	// Center of the orbit
	ofDrawCircle(cellCenter(CELL_ORBIT), 3);

	// Captions of the ColorSpace sample
	glm::vec2 c = cellCenter(CELL_COLOR_SPACE);
	for (int i = 0; i < 2; i++) {
		std::string caption = (i == 0) ? "RGB" : "HSB";
		float width = labelFont.stringWidth(caption);
		labelFont.drawString(caption, c.x - 75 + 150 * i - width * 0.5f, c.y + 85);
	}
	ofPopStyle();
}

//--------------------------------------------------------------
ofxMotion2D& ofApp::add(ofxMotion2D& motion) {
	motions.push_back(&motion);
	return motion;
}
