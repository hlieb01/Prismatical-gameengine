# Prismatical engine — implementation status

## Verified in this repository (2026-12-07)

A small C++17 proof of concept now exists: `Vec<N>`, `Track<N>`, `Transport<N>`, and `AsciiBackend2D` (terminal-only projection of a 1D track). `src/main.cpp` advances a train along a 20-unit track. This is not Prismalang, not an LLVM compiler/JIT, not a windowed/GPU renderer, and not a production engine.

Verification performed:

- `make test` passed with `-Wall -Wextra -Wpedantic -Werror`.
- `make demo` exited successfully and reached `distance=20/20`, `arrived=yes`.
- The test binary passed with AddressSanitizer and UndefinedBehaviorSanitizer.
- Tests cover vector arithmetic, track length/interpolation, movement, endpoint clamping, zero-length tracks, invalid inputs, and renderer updates including track endpoints.

## Next roadmap item (planned, not implemented)

The concept lists v0.2 as 2D sprites, AABB, tiles, and scenes. This is a substantial milestone; scope it into small increments and add tests before implementation. No 2D sprite/tile/scene subsystem is present yet.
