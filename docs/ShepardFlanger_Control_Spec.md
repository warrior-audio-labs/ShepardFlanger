# Shepard Flanger — Control Spec (v1)

## Status
Designed 2026-12-20. NOT BUILT. Append-only IDs when built; manifest major = 2.

## Panel / control groups (contiguous tab order)

### 1) Motion
- **Direction** (switch): `Up` / `Down` (default `Up`).
- **Rate** (knob): Shepard motion speed, 0.01 Hz to 5.0 Hz (default 0.20 Hz).

### 2) Tone
- **Feedback** (knob): feedback amount, 0% to 100% (default 15%, clamped safe).
- **Flange Depth** (knob): depth/center delay range, 0% to 100% (default 35%).
- **Mix** (knob): dry/wet mix, 0% to 100% (default 50%).

### 3) CV
All CV inputs are standard VCV inputs. CV is safely scaled/clamped to parameter ranges.
- **Rate CV Input** + **Rate CV Mode** (`Off/Attenuator/Attenuverter`) + **Rate CV Amount** (0% to 100%, default 100%)
- **Feedback CV Input** + **Feedback CV Mode** + **Feedback CV Amount** (0% to 100%, default 100%)
- **Mix CV Input** + **Mix CV Mode** + **Mix CV Amount** (0% to 100%, default 100%)

### 4) Audio I/O
- **Audio In L (Mono)** (input)
- **Audio In R** (input, normalled to L when unconnected)
- **Audio Out L (Mono)** (output)
- **Audio Out R** (output)

Output behaviour: stereo processing when both channels are active. If right input is unconnected, left input is processed as mono source; outputs provide a stable mono-compatible signal.

## Defaults
- Direction Up, Rate 0.20 Hz, Feedback 15%, Flange Depth 35%, Mix 50%, CV modes Off, CV amounts 100%.

## Accessibility notes
- Clear names; no hidden gestures.
- CV mode order: `Off, Attenuator, Attenuverter`.
- Tab order follows group order above.
- All controls use standard VCV widgets and real units/labels where possible.
