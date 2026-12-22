#pragma once
#include <memory>
#include <vector>
#include "MotionTransform3D.h"

namespace OFX_MOTION_3D {
	// Runs several motions on one object at the same time.
	// Every child is set up with the same initial values, and the results are combined:
	//   position    : initial position + sum of each child's movement
	//   scale       : initial scale * product of each child's scale ratio
	//   orientation : each child's rotation applied in order to the initial orientation
	// Add the children with add() before setup(), then start each child with its own start*().
	class Parallel : public MotionTransform3D {
	private:
		std::vector<std::unique_ptr<MotionTransform3D>> children;
		glm::vec3 posSetup = glm::vec3(0, 0, 0);
		glm::vec3 scaleSetup = glm::vec3(1, 1, 1);
		glm::quat orientationSetup = glm::quat(1, 0, 0, 0);

		static glm::vec3 ratio(glm::vec3 a, glm::vec3 b) {
			return glm::vec3(b.x != 0.0f ? a.x / b.x : 1.0f, b.y != 0.0f ? a.y / b.y : 1.0f, b.z != 0.0f ? a.z / b.z : 1.0f);
		}

	public:
		// Takes ownership of the motion and returns a pointer to it, to call its start*()
		template <typename T>
		T* add(std::unique_ptr<T> motion) {
			T* ptr = motion.get();
			children.push_back(std::move(motion));
			return ptr;
		}

		void setup(float now, glm::vec3 pos, glm::vec3 scale, glm::quat orientation) override {
			MotionTransform3D::setup(now, pos, scale, orientation);
			posSetup = pos;
			scaleSetup = scale;
			orientationSetup = orientation;
			for (auto& child : children) {
				child->setup(now, pos, scale, orientation);
			}
		}

		void update(const float currentTime) override {
			this->currentTime = currentTime;
			glm::vec3 posSum = posSetup;
			glm::vec3 scaleRatio(1, 1, 1);
			glm::quat rotation(1, 0, 0, 0);
			bool bRunning = false;
			bool bStarted = false;
			glm::quat inverseSetup = glm::inverse(orientationSetup);

			for (auto& child : children) {
				child->update(currentTime);
				posSum += child->getPos() - posSetup;
				scaleRatio *= ratio(child->getScale(), scaleSetup);
				rotation = (child->getOrientation() * inverseSetup) * rotation;
				if (child->getState() == RUNNING) bRunning = true;
				if (child->getState() != IDLING) bStarted = true;
			}

			if (bStarted) {
				pos = posSum;
				scale = scaleSetup * scaleRatio;
				orientation = rotation * orientationSetup;
			}
			if (bRunning) {
				parameter.state = RUNNING;
			}
			else if (bStarted) {
				parameter.state = DONE;
			}
			else {
				parameter.state = IDLING;
			}
		}
	};
}
