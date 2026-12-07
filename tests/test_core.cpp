#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

#include "prismatical/game/track.hpp"
#include "prismatical/game/transport.hpp"
#include "prismatical/render/ascii_backend_2d.hpp"

namespace {

void require(bool condition, const std::string& message) {
    if (!condition) throw std::runtime_error(message);
}

bool close(double actual, double expected) {
    return std::abs(actual - expected) < 1e-9;
}

void test_vec() {
    const prismatical::Vec<2> a{3.0, 4.0};
    const prismatical::Vec<2> b{1.0, 2.0};
    require(close(a.length(), 5.0), "Vec length");
    require(close(a.dot(b), 11.0), "Vec dot product");
    require(close((a + b)[0], 4.0) && close((a - b)[1], 2.0), "Vec arithmetic");
}

void test_track_and_transport() {
    using namespace prismatical;
    const Track<1> track(Vec<1>{0.0}, Vec<1>{10.0});
    require(close(track.length(), 10.0), "Track length");

    Transport<1> train(track, 2.0);
    train.advance(1.5);
    require(close(train.distance(), 3.0), "Transport distance after advance");
    require(close(train.position()[0], 3.0), "Transport position after advance");
    require(!train.arrived(), "Train should not have arrived early");

    train.advance(100.0);
    require(close(train.distance(), 10.0), "Transport must clamp at track end");
    require(train.arrived(), "Train should arrive at track end");

    const Track<1> zero_track(Vec<1>{5.0}, Vec<1>{5.0});
    Transport<1> stationary(zero_track, 0.0);
    require(stationary.arrived(), "Zero-length track is already complete");
    require(close(stationary.position()[0], 5.0), "Zero-length track position");
}

void test_invalid_inputs() {
    using namespace prismatical;
    bool caught = false;
    try { (void)Vec<2>{1.0}; } catch (const std::invalid_argument&) { caught = true; }
    require(caught, "Wrong Vec dimension must throw");

    const Track<1> track(Vec<1>{0.0}, Vec<1>{1.0});
    caught = false;
    try { Transport<1> invalid(track, -1.0); (void)invalid; }
    catch (const std::invalid_argument&) { caught = true; }
    require(caught, "Negative speed must throw");

    Transport<1> train(track, 1.0);
    caught = false;
    try { train.advance(-0.1); } catch (const std::invalid_argument&) { caught = true; }
    require(caught, "Negative elapsed time must throw");
}

void test_ascii_backend() {
    using namespace prismatical;
    const Track<1> track(Vec<1>{0.0}, Vec<1>{4.0});
    Transport<1> train(track, 1.0);
    const AsciiBackend2D renderer(9);
    const std::string at_start = renderer.render(track, train);
    require(at_start.find("2D ASCII projection") != std::string::npos, "Backend header");
    require(at_start.find("distance=0/4") != std::string::npos, "Backend state");
    require(at_start.find('T') != std::string::npos, "Train marker should be visible at start");
    train.advance(2.0);
    const std::string at_middle = renderer.render(track, train);
    require(at_start != at_middle, "Renderer should reflect transport movement");
    require(at_middle.find("distance=2/4") != std::string::npos, "Backend updated state");
    train.advance(2.0);
    const std::string at_end = renderer.render(track, train);
    require(at_end.find("distance=4/4") != std::string::npos, "Backend should show arrival");
    require(at_end.find('T') != std::string::npos, "Train marker should be visible at end");
}

}  // namespace

int main() {
    try {
        test_vec();
        test_track_and_transport();
        test_invalid_inputs();
        test_ascii_backend();
        std::cout << "All core tests passed.\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Test failure: " << error.what() << '\n';
        return 1;
    }
}
