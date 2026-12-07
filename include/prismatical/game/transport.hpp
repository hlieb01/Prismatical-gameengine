#pragma once

#include <algorithm>
#include <stdexcept>

#include "prismatical/game/track.hpp"

namespace prismatical {

template <std::size_t N>
class Transport {
public:
    Transport(const Track<N>& track, double speed)
        : track_(track), speed_(speed), distance_(0.0) {
        if (speed < 0.0) throw std::invalid_argument("Transport speed cannot be negative");
    }

    void advance(double seconds) {
        if (seconds < 0.0) throw std::invalid_argument("Elapsed time cannot be negative");
        distance_ = std::min(track_.length(), distance_ + speed_ * seconds);
    }

    double distance() const { return distance_; }
    double speed() const { return speed_; }
    bool arrived() const { return distance_ >= track_.length(); }
    Vec<N> position() const { return track_.position_at(distance_); }

private:
    const Track<N>& track_;
    double speed_;
    double distance_;
};

}  // namespace prismatical
