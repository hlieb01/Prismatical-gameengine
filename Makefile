CXX ?= c++
CPPFLAGS ?= -Iinclude
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -Werror -O2
BUILD_DIR := build

.PHONY: all demo test clean
all: demo

demo: $(BUILD_DIR)/train_demo
	./$(BUILD_DIR)/train_demo

$(BUILD_DIR)/train_demo: src/main.cpp include/prismatical/math/vec.hpp include/prismatical/game/track.hpp include/prismatical/game/transport.hpp include/prismatical/render/ascii_backend_2d.hpp
	mkdir -p $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) src/main.cpp -o $@

$(BUILD_DIR)/test_core: tests/test_core.cpp include/prismatical/math/vec.hpp include/prismatical/game/track.hpp include/prismatical/game/transport.hpp include/prismatical/render/ascii_backend_2d.hpp
	mkdir -p $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/test_core.cpp -o $@

test: $(BUILD_DIR)/test_core
	./$(BUILD_DIR)/test_core

clean:
	rm -rf $(BUILD_DIR)
