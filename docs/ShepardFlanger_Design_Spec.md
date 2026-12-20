# Shepard Flanger — Design Spec (v1)

## Status
Designed 2026-12-20. **NOT BUILT**. Do not build until the owner gives explicit go-ahead. When built, follow the full mandatory completion cycle (bug/accessibility/stability/reliability sweeps, behaviour-preserving cleanup, safe refinements, manifest major = 2 check, clean hash-verified install, test-build copy to default test-build location, memory update). Publish to GitHub / refresh Battlestation / copy to live-machine location only on explicit owner go-ahead.

## Locked description (owner-provided, reviewed)
This is **Shepard Flanger**, a plugin module for VCV Rack. It is a Shepard-tone-style flanger, applying Shepard-tone principles to a flanger effect rather than sound generation, creating an endlessly rising or falling flanging effect.

I made this because I wanted a Shepard-style flanger in VCV Rack, and there was no dedicated module for this effect. Stereo in/out (left input acts as mono when the right input is not connected). It is 100% compatible with RackAccess and should be 100% usable by blind users using screen readers.

It was vibe-coded with AI (OpenCode specifically). I am not a software developer and I do not claim to be one. If you are a user, feel free to enjoy this plugin and submit any bugs or errors you encounter. If you are a developer and feel that you can make a meaningful contribution to this project, then please feel free to submit your contributions for review.

## Purpose
Shepard Flanger is an accessible RackAccess-first VCV Rack audio effect module that creates a **Shepard-tone/barberpole flanger illusion**: flanger comb/notch movement that seems to rise or fall endlessly.

## Scope (v1)
- One module/plugin package: `ShepardFlanger` (separate plugin). Plugin slug/model: `ShepardFlanger` (manifest major must be 2).
- Stereo audio in/out. Left input acts as mono when right input is unconnected.
- Direction Up/Down.
- Rate (0.01–5.0 Hz), Feedback (0–100%, clamped safe), Flange Depth (0–100%), Mix (0–100%).
- CV control for key parameters with clear CV mode/amount semantics (`Off/Attenuator/Attenuverter`).
- Standard VCV controls/ports only. No hidden gestures.

## Non-goals (v1)
- No DJ mode (belongs to Shepard Filter).
- No menu-only essential controls.

## Accessibility / RackAccess (non-negotiable)
- Full RackAccess compatibility.
- Standard Rack params/inputs/outputs with clear spoken names.
- Contiguous functional groups in panel layout and tab order.
- No hidden-gesture-only actions.
- No tab-order regressions.

## Audio behaviour
- Short modulated delays create flanger comb filtering.
- Shepard/barberpole crossfading makes motion appear endlessly rising or falling.
- Feedback increases intensity (clamped for stability).
- Flange Depth controls sweep depth/center delay range.
- Mix blends dry/wet.

## Risks / watch items
- Feedback runaway/clipping — clamp hard.
- Delay modulation zippering — smooth.
- Tab-order regressions.

## Build-readiness notes
- Manifest `version` must start with `2.` (Rack 2 ABI major). Check before packaging.
- IDs/params/ports append-only once built.
- Use standard VCV widgets/components only.
- Keep panel/tab order contiguous by group: Motion, Tone, CV, Audio I/O.
- Feedback and output paths must be clamped/safe (no NaN/inf, no runaway).
- Delay modulation should be smoothed to avoid zippering.

## Acceptance (high level)
- Up/Down endless motion audible and stable.
- Rate/Feedback/Flange Depth/Mix work.
- Stereo/mono input rule works.
- No crashes/instability/accessibility regressions.
