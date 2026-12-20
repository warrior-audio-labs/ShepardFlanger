# Shepard Flanger — Implementation Plan (v1)

## Status
Designed 2026-12-20. NOT BUILT. Build only on explicit owner go-ahead.

## Build order
1. Scaffold separate plugin project `ShepardFlanger` (plugin.json, Makefile, src/plugin.hpp/cpp, src/ShepardFlanger.cpp, res/SVG, LICENSE, .gitignore, docs present).
2. Confirm manifest major = 2 (Rack 2) before any package.
3. Implement params/ports with IDs append-only from start.
4. Implement stereo/mono input normalising (L normalled to R when R unconnected) and stable output behaviour.
5. Implement Shepard flanger DSP (delays, Shepard crossfade, Direction/Rate/Feedback/Flange Depth/Mix).
6. Clamp feedback/output for stability (no NaN/inf, no runaway); smooth modulation.
7. Lay out panel contiguously; verify tab order.
8. Run mandatory sweeps (bug/accessibility/stability/reliability/cleanup/refinements). Rebuild clean after cleanup/refinements.
9. Build/dist/install hash-verified; copy test build to default test-build location.
10. Update MemoryWrites. Publish GitHub + refresh Battlestation + copy live machine only on explicit owner go-ahead.

## Post-build procedure (owner instruction)
- Install to VCV Rack plugin directory.
- Copy/package to test build location and live machine folder.
- Publish to GitHub with cross-platform assets.
- Refresh Battlestation with updated changes; ensure any missing plugins are added.
- Ensure Battlestation releases are cross-platform.
