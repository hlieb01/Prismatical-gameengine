#include <iostream>

#include "prismatical/game/track.hpp"
#include "prismatical/game/transport.hpp"
#include "prismatical/render/ascii_backend_2d.hpp"

int main() {
    using namespace prismatical;

    const Track<1> track(Vec<1>{0.0}, Vec<1>{20.0});
    Transport<1> train(track, 4.0);
    const AsciiBackend2D renderer;

    std::cout << renderer.render(track, train);
    for (int tick = 0; tick < 100 && !train.arrived(); ++tick) {
        train.advance(0.5);
        std::cout << renderer.render(track, train);
    }

    return train.arrived() ? 0 : 1;
}
