#pragma once
#include <vector>
#include "MotionTransform2D.h"

namespace OFX_MOTION_2D {
	// Moves along a path of points at a constant speed (by length along the path).
	// points  : absolute coordinates, at least 2 points
	// bSmooth : true makes a smooth curve through the points (Catmull-Rom)
	// bOrient : true turns the object to face the direction of travel
	class Path : public MotionTransform2D {
	private:
		std::vector<glm::vec2> points;
		std::vector<float> lengths;  // cumulative length at each point
		bool bOrient = false;

		static glm::vec2 catmullRom(glm::vec2 p0, glm::vec2 p1, glm::vec2 p2, glm::vec2 p3, float t) {
			float t2 = t * t;
			float t3 = t2 * t;
			return 0.5f * ((2.0f * p1) + (-p0 + p2) * t + (2.0f * p0 - 5.0f * p1 + 4.0f * p2 - p3) * t2 + (-p0 + 3.0f * p1 - 3.0f * p2 + p3) * t3);
		}

		static std::vector<glm::vec2> smooth(const std::vector<glm::vec2>& src) {
			const int segments = 16;
			std::vector<glm::vec2> dst;
			int n = (int)src.size();
			for (int i = 0; i < n - 1; i++) {
				glm::vec2 p0 = src[std::max(i - 1, 0)];
				glm::vec2 p3 = src[std::min(i + 2, n - 1)];
				for (int s = 0; s < segments; s++) {
					dst.push_back(catmullRom(p0, src[i], src[i + 1], p3, (float)s / segments));
				}
			}
			dst.push_back(src.back());
			return dst;
		}

		// Returns the segment index and the position at the given length along the path
		size_t locate(float distance, glm::vec2& point) const {
			distance = ofClamp(distance, 0.0, lengths.back());
			size_t i = 1;
			while (i < lengths.size() - 1 && lengths[i] < distance) i++;
			float segment = lengths[i] - lengths[i - 1];
			float t = segment > 0.0f ? (distance - lengths[i - 1]) / segment : 0.0f;
			point = points[i - 1] + (points[i] - points[i - 1]) * t;
			return i;
		}

	public:
		void update(const float currentTime) override {
			this->currentTime = currentTime;
			if (parameter.state == RUNNING) {
				float time = timer(parameter.durationTime, currentTime, parameter.startTime, [&]() {
					parameter.state = DONE;
					});

				float distance = ofxeasing::map_clamp(time, 0.0, parameter.durationTime, 0.0, lengths.back(), parameter.easing);
				size_t i = locate(distance, pos);
				if (bOrient) {
					glm::vec2 direction = points[i] - points[i - 1];
					if (glm::length(direction) > 0.0f) {
						degrees = degreesStart + glm::degrees(atan2(direction.y, direction.x));
					}
				}
			}
		}

		void startPath(const std::vector<glm::vec2>& points, bool bSmooth, bool bOrient, float duration, float delay, ofxeasing::function easing) override {
			if (points.size() < 2) {
				return;
			}
			this->points = bSmooth ? smooth(points) : points;
			lengths.assign(1, 0.0f);
			for (size_t i = 1; i < this->points.size(); i++) {
				lengths.push_back(lengths.back() + glm::distance(this->points[i - 1], this->points[i]));
			}
			this->bOrient = bOrient;
			degreesStart = degrees;
			if (bOrient) bRotate = true;
			parameter.startTime = currentTime + delay;
			parameter.durationTime = duration;
			parameter.easing = easing;
			parameter.state = RUNNING;
		}
	};
}
