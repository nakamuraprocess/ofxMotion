#pragma once

#include "ofMain.h"
#include "ofxMotion2D.h"

class ofApp : public ofBaseApp{

	public:
		void setup();
		void update();
		void draw();

		void timer(float now);

		void keyPressed(int key);
		void keyReleased(int key);
		void mouseMoved(int x, int y );
		void mouseDragged(int x, int y, int button);
		void mousePressed(int x, int y, int button);
		void mouseReleased(int x, int y, int button);
		void mouseEntered(int x, int y);
		void mouseExited(int x, int y);
		void windowResized(int w, int h);
		void dragEvent(ofDragInfo dragInfo);
		void gotMessage(ofMessage msg);

		ofImage image;
		ofTrueTypeFont font;
		
		ofxMotion2D motionMoveLiner[6];
		ofxMotion2D motionMoveCurve[6];
		ofxMotion2D motionColor;
		ofxMotion2D motionSignedNoise[5];
		ofxMotion2D motionRotate[5];
		ofxMotion2D motionScale[3];
		ofxMotion2D motionMoveRadial[10];
		ofxMotion2D motionImage;
		ofxMotion2D motionText[10];

		// Samples of the newer motions (bottom row)
		void setupNewMotions();
		void startNewMotions();
		void drawNewMotionLabels();

		ofxMotion2D motionOscillate[2];
		ofxMotion2D motionShake;
		ofxMotion2D motionSpring;
		ofxMotion2D motionProjectile;
		ofxMotion2D motionSpiral[8];
		ofxMotion2D motionPath;
		ofxMotion2D motionOrbit[3];
		ofxMotion2D motionSkew;
		ofxMotion2D motionFlip;
		ofxMotion2D motionParallel;
		OFX_MOTION_2D::MoveLiner* parallelLiner = nullptr;
		OFX_MOTION_2D::Rotate* parallelRotate = nullptr;
		OFX_MOTION_2D::Scale* parallelScale = nullptr;

		std::vector<ofxMotion2D*> newMotions;  // all motions in the bottom row
		bool bToggle = false;                  // switches direction every cycle
	
		float now = 0.0f, delta = 0.0f, fps = 60.0f;
		float timerLapTime = 0.0;
		float timerSleepTime = 3.0;
};
