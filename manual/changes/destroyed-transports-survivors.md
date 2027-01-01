---
title: The crew of a destroyed transport can now get out if no passenger does
category: feature
release: 0.3.0
targets:
- type: key
  id: Crewed
  effect: changed
- type: system
  id: destruction-and-debris
  effect: changed
- type: system
  id: transports
  effect: changed
credit:
- JoyfulShush
---

Vehicles with [`Passengers`](/keys/passengers/) above `0` never had a [crew](/systems/destruction-and-debris/#vehicle-and-aircraft-crews) that could get out, even when they were empty. Now they do if they have [`Crewed=yes`](/keys/crewed/).

If a transport shouldn't have a crew, set `Crewed=no`.
