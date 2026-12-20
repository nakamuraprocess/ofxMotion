#pragma once
#include "MotionTransform2D.h"
#include "MoveLiner.h"
#include "Rotate.h"
#include "Scale.h"

namespace OFX_MOTION_2D {
	class MoveLinerRotateScale : public MotionTransform2D {
	public:
		// Set up the inner motions together with this motion, using the same initial time
		void setup(float now, glm::vec2 pos, glm::vec2 posInitial, glm::vec2 scale, float width, float height, float widthInitial, float heightInitial, float degrees) override {
			MotionTransform2D::setup(now, pos, posInitial, scale, width, height, widthInitial, heightInitial, degrees);
			moveLiner.setup(now, pos, posInitial, scale, width, height, widthInitial, heightInitial, degrees);
			rotateTo.setup(now, pos, posInitial, scale, width, height, widthInitial, heightInitial, degrees);
			scaleTo.setup(now, pos, posInitial, scale, width, height, widthInitial, heightInitial, degrees);
		}

		void update(const float currentTime) {
			this->currentTime = currentTime;
			moveLiner.update(currentTime);
			rotateTo.update(currentTime);
			scaleTo.update(currentTime);

			if (parameter.state == RUNNING) {
				pos = moveLiner.getPos();
				degrees = rotateTo.getDegrees();
				width = widthInitial * scaleTo.getScale().x;
				height = heightInitial * scaleTo.getScale().y;

				if (moveLiner.getState() == DONE && rotateTo.getState() == DONE && scaleTo.getState() == DONE) {
					parameter.state = DONE;
				}
			}
		}

		void startMoveLiner(glm::vec2 distance, float duration, float delay, ofxeasing::function easing) {
			parameter.state = RUNNING;
			moveLiner.startMoveLiner(distance, duration, delay, easing);
		}

		void startRotate(float distance, float anchorPosForRotation, float duration, ofxeasing::function easing) {
			parameter.state = RUNNING;
			rotateTo.startRotate(distance, anchorPosForRotation, duration, easing);
		}

		void startScale(glm::vec2 scaleEnd, float duration, float delay, ofxeasing::function easing) {
			parameter.state = RUNNING;
			scaleTo.startScale(scaleEnd, duration, delay, easing);
		}

	private:
		OFX_MOTION_2D::MoveLiner moveLiner;
		OFX_MOTION_2D::Rotate rotateTo;
		OFX_MOTION_2D::Scale scaleTo;
	};
}
