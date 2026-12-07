# Prismatical engine — owner-provided plan

## Identity and boundary

**Prismatical is the N-dimensional game engine. Prismalang is the separate programming language.** The engine may later host Prisma-3x scripts, but source language design, compiler, and LLVM/JIT are not engine code and belong in the language project.

## Intended engine architecture

The concept describes one engine/core rather than separate 1D–10D engines. Planned layers are: built-in editor; script host for Prisma-3x and `.prismdl` JIT; gameplay systems (ECS, physics, scene, audio); renderer backends (2D/3D/4D/ND); platform services (window, input, files, time). Generic N-dimensional `Vec<N>` and `Mat<N>` are intended to avoid duplicated math cores.

Planned engine differentiators include mixed-dimension MULTID scenes, hot reload that preserves running state, an in-editor REPL integration, and dimension selection when creating a scene. These are plans, not currently implemented features.

## Target honesty

The intended product focus is 1D–3D. 4D is niche; 5D–10D are art, demo, visualization, and research territory rather than promised mainstream games. Do not market this as a Unity/Godot/Unreal replacement or as an already complete N-dimensional game engine.

## Formats and ecosystem boundary

The concept names engine-related formats `.prismlib` (native engine library) and `.prismidl` (IDL), plus user content `.prismas` (scene) and `.prismat` (asset). `.prismdl` is the planned compiled language module. SDKShop is a package-registry project using GitHub `index.yaml`; it is an ecosystem service, not automatically engine code. Planned package safeguards: SHA-256, Ed25519 signatures, ABI compatibility, and engine-version bounds.

## Distribution (planned)

v0.1 was planned for PC only with `install.sh` and GitHub Releases, with sdk-pc, editor-pc, and runtime-pc bundles on Windows x64, Linux x64, and macOS ARM64. Android/VR/Web are reserved for later consideration; consoles are explicitly out of scope.
