# Prismatical engine — scope constraints

The owner-provided note sets these engine boundaries; a newer explicit owner decision takes precedence.

- Keep Prismalang (the programming language) separate from Prismatical (the engine). Do not describe the game engine as the language or place engine implementation in the language repository.
- Build one dimension-generic core, not ten duplicated engines. Treat 1D–3D as intended product targets, 4D as niche, and 5D–10D as art/research/demo targets.
- Do not promise that the engine beats or replaces Unity, Godot, or Unreal.
- No console targets (Xbox/PlayStation/Switch); the concept excludes them. Android, VR, and Web are reserved/future possibilities, not v0.1 targets.
- Do not add unrelated packages/features before a runnable baseline. The 1D proof is now verified; proceed only in bounded, testable increments.
- Editor, LLVM/JIT integration, ECS, physics, scenes, audio, real-time graphical backends, hot reload, REPL, and SDKShop are planned unless corresponding implementation and tests exist.
- SDKShop package requirements in the plan—SHA-256, Ed25519 signature, ABI and engine-version compatibility—are security requirements for that future registry design, not optional extras.
