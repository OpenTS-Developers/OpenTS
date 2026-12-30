---
title: Allow each gate to have its own sounds for opening and closing
category: feature
release: 0.2.0
targets:
- type: key
  id: GateUpSound
  effect: added
- type: key
  id: GateDownSound
  effect: added
- type: format
  id: save-games
  effect: changed
credit: 
  - JoyfulShush
  - CCHyper
---

[`GateDownSound`](/keys/gatedownsound/) is played when a closed gate starts to open, and [`GateUpSound`](/keys/gateupsound/) when it starts to close. They replace the global [`GateDown`](/keys/gatedown/) and [`GateUp`](/keys/gateup/) sounds for this gate.

Credits to CCHyper for their original Vinifera implementation for this feature.
