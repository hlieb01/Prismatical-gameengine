# Prismatical — game engine

**Prismatical is the game engine. Prismalang is a separate programming language.** This repository is the engine project; it is not the language compiler repository. The engine is intended to host Prisma-3x scripts in a later integration, but that does not make the language part of the engine implementation.

## Current implementation

This repository contains a small C++17 proof of concept for the first engine milestone: generic `Vec<N>`, `Track<N>`, a constant-speed `Transport<N>`, and `AsciiBackend2D`, a terminal visualization of the 1D train. It is not a production renderer, not a complete game engine, and does not contain Prisma-3x, LLVM/JIT, or an editor.

## Requirements and commands

Requirements: a C++17 compiler (`c++`/`g++`) and GNU Make; no third-party libraries are needed.

```sh
make demo
make test
```

The demo advances a train at 4 units/second over a 20-unit track in half-second steps and exits successfully on arrival. Tests cover vector math, track interpolation, movement, endpoint clamping, invalid inputs, zero-length tracks, and ASCII rendering.

## Scope

The concept's near-term engine focus is 1D–3D; 4D is niche and 5D–10D are art/research targets. Do not claim those higher dimensions are finished games. v0.2 lists 2D sprites, AABB, tiles, and scenes, but the current prototype does not implement them. Keep next work incremental and testable.

See [`MEMORY_FILES/`](MEMORY_FILES/00_INDEX.md) for engine-specific working context and the repository map.
