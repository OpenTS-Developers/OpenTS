---
title: Fix units that are no longer on the map still revealing it
category: fix
release: 0.2.0
targets:
- type: system
  id: map-visibility
  effect: changed
credit: [ZivDero, JoyfulShush]
---

Units and buildings that weren't on the map anymore could still reveal the area around their last position. Now only units and buildings on the map reveal the area around them.

JoyfulShush wrote the Vinifera fix that this is based on.
