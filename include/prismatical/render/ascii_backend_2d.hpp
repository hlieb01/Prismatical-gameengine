#pragma once

#include <algorithm>
#include <sstream>
#include <stdexcept>
#include <string>

#include "prismatical/game/track.hpp"
#include "prismatical/game/transport.hpp"

namespace prismatical {

class AsciiBackend2D {
public:
    explicit AsciiBackend2D(std::size_t interior_width = 31) : width_(interior_width) {
        if (width_ < 3) throw std::invalid_argument("ASCII backend width must be at least 3");
    }

    std::string render(const Track<1>& track, const Transport<1>& transport) const {
        const std::size_t marker_count = width_ - 3;
        const double ratio = track.length() == 0.0 ? 0.0 : transport.distance() / track.length();
        const std::size_t marker = 1 + static_cast<std::size_t>(
            std::clamp(ratio, 0.0, 1.0) * static_cast<double>(marker_count));

        std::string upper(width_, '=');
        std::string lower(width_, '=');
        std::string train(width_, ' ');
        train.front() = '|';
        train.back() = '|';
        train[marker] = 'T';

        std::ostringstream output;
        output << "2D ASCII projection of a 1D track\n"
               << '+' << std::string(width_, '-') << "+\n"
               << upper.front() << train.substr(1, width_ - 2) << upper.back() << "\n"
               << lower.front() << std::string(width_ - 2, ' ') << lower.back() << "\n"
               << '+' << std::string(width_, '-') << "+\n"
               << "distance=" << transport.distance() << '/' << track.length()
               << " speed=" << transport.speed() << " arrived="
               << (transport.arrived() ? "yes" : "no") << '\n';
        return output.str();
    }

private:
    std::size_t width_;
};

}  // namespace prismatical
