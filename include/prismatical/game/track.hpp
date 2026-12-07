#pragma once

#include <algorithm>
#include <stdexcept>

#include "prismatical/math/vec.hpp"

namespace prismatical {

template <std::size_t N>
class Track {
public:
    Track(Vec<N> start, Vec<N> end) : start_(start), end_(end), length_((end - start).length()) {}

    const Vec<N>& start() const { return start_; }
    const Vec<N>& end() const { return end_; }
    double length() const { return length_; }

    Vec<N> position_at(double distance) const {
        if (distance < 0.0) throw std::invalid_argument("Track distance cannot be negative");
        if (length_ == 0.0) return start_;
        const double t = std::clamp(distance / length_, 0.0, 1.0);
        return start_ + (end_ - start_) * t;
    }

private:
    Vec<N> start_;
    Vec<N> end_;
    double length_;
};

}  // namespace prismatical
