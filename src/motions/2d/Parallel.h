#pragma once
#include <memory>
#include <vector>
#include "MotionTransform2D.h"

namespace OFX_MOTION_2D {
	// Runs several transform motions on one object at the same time.
	//
	// Each child motion is set up with the same initial values, and their changes are combined:
	//   position : initial position + sum of each child's offset from the initial position
	//   scale    : initial scale * product of each child's scale ratio
	//   rotation : initial angle + sum of each child's change in angle
//   skew     : initial skew + sum of each child's change in skew
//   flip     : initial flip * product of each child's flip ratio
	//
	// Usage:
	//   auto parallel = std::make_unique<OFX_MOTION_2D::Parallel>();
	//   auto* linear  = parallel->add(std::make_unique<OFX_MOTION_2D::MoveLinear>());
	//   auto* circle = parallel->add(std::make_unique<OFX_MOTION_2D::MoveCircle>());
	//   motion.setMotionTransform(std::move(parallel));
	//   motion.setup(now, ...);
	//   linear->startMoveLinear(...);
	//   circle->startMoveCircle(...);
	class Parallel : public MotionTransform2D {
	public:
		// Adds a child motion and returns it, so its start*() can be called later.
		// The returned pointer is owned by this Parallel; do not delete it.
		template <typename T>
		T* add(std::unique_ptr<T> motion) {
			T* ptr = motion.get();
			if (bDoneSetup) {
				// Added after setup(): set it up with the same initial values
				ptr->setup(currentTime, posSetup, posInitial, scaleSetup, width, height, widthInitial, heightInitial, degreesSetup);
			}
			children.push_back(std::move(motion));
			return ptr;
		}

		// Returns the child motion at the given index (in the order of add()).
		MotionTransform2D* get(size_t index) {
			return index < children.size() ? children[index].get() : nullptr;
		}

		size_t size() const {
			return children.size();
		}

		void setup(float now, glm::vec2 pos, glm::vec2 posInitial, glm::vec2 scale, float width, float height, float widthInitial, float heightInitial, float degrees) override {
			MotionTransform2D::setup(now, pos, posInitial, scale, width, height, widthInitial, heightInitial, degrees);
			posSetup = pos;
			scaleSetup = scale;
			degreesSetup = degrees;
			skewSetup = skew;
			flipSetup = flip;
			for (auto& child : children) {
				child->setup(now, pos, posInitial, scale, width, height, widthInitial, heightInitial, degrees);
			}
			bDoneSetup = true;
		}

		void update(const float currentTime) override {
			this->currentTime = currentTime;

			bool bRunning = false;
			bool bStarted = false;
			glm::vec2 posSum = posSetup;
			glm::vec2 scaleRatio(1.0, 1.0);
			float degreesSum = degreesSetup;
			glm::vec2 skewSum = skewSetup;
			glm::vec2 flipRatio(1.0, 1.0);

			for (auto& child : children) {
				child->update(currentTime);

				MotionState state = child->getState();
				if (state == RUNNING) bRunning = true;
				if (state != IDLING) bStarted = true;

				posSum += child->getPos() - posSetup;
				scaleRatio *= ratio(child->getScale(), scaleSetup);
				degreesSum += child->getDegrees() - degreesSetup;
				skewSum += child->getSkew() - skewSetup;
				flipRatio *= ratio(child->getFlip(), flipSetup);
				if (child->isRotate()) {
					bRotate = true;
					anchorPosForRotation = child->getAnchorPosForRotation();
				}
			}

			if (bStarted) {
				pos = posSum;
				scale = scaleSetup * scaleRatio;
				width = widthInitial * scale.x;
				height = heightInitial * scale.y;
				degrees = degreesSum;
				skew = skewSum;
				flip = flipSetup * flipRatio;
			}

			// RUNNING while any child is running, DONE when all started children have finished
			if (bRunning) {
				parameter.state = RUNNING;
			}
			else if (bStarted) {
				parameter.state = DONE;
			}
		}

	private:
		static glm::vec2 ratio(glm::vec2 value, glm::vec2 base) {
			return glm::vec2(base.x != 0.0f ? value.x / base.x : 1.0f, base.y != 0.0f ? value.y / base.y : 1.0f);
		}

		std::vector<std::unique_ptr<MotionTransform2D>> children;
		bool bDoneSetup = false;
		glm::vec2 posSetup = glm::vec2(0, 0);
		glm::vec2 scaleSetup = glm::vec2(1, 1);
		float degreesSetup = 0.0f;
		glm::vec2 skewSetup = glm::vec2(0, 0);
		glm::vec2 flipSetup = glm::vec2(1, 1);
	};
}
