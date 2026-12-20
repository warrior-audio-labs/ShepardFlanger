# Shepard Flanger — Acceptance Checklist (v1)

## Status
Designed 2026-12-20. NOT BUILT.

## Functional
- [ ] Direction Up/Down works.
- [ ] Rate works (0.01–5.0 Hz).
- [ ] Feedback works and is stable (clamped).
- [ ] Flange Depth works (0–100%).
- [ ] Mix works.
- [ ] CV inputs/mode/amount work (Off/Attenuator/Attenuverter).
- [ ] Stereo/mono input rule works.

## Accessibility / RackAccess
- [ ] Clear names, standard widgets.
- [ ] No hidden-gesture-only essential action.
- [ ] Contiguous tab order.
- [ ] No tab-order regressions.

## Stability / reliability
- [ ] No NaN/inf, no runaway feedback.
- [ ] No crashes on extreme settings.
- [ ] Sample-rate safe.

## Release/build
- [ ] Manifest major = 2.
- [ ] Clean build/dist.
- [ ] Hash-verified install.
- [ ] Test build copied.
- [ ] MemoryWrites updated.
- [ ] GitHub cross-platform publish + Battlestation refresh + live-machine copy only on explicit owner go-ahead.
