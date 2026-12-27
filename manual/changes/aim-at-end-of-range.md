---
title: Aim the same way on every machine at the end of a weapon's range
category: fix
release: 0.3.0
targets:
- type: key
  id: Arcing
  effect: changed
- type: system
  id: firing-geometry
  effect: changed
credit:
- EJ
---

When a target stood at the very end of the distance a weapon's launch speed can reach, the choice between aiming the flat arc up or down read a value that was never set. The barrel, and the launch of an [`Arcing=yes`](/keys/arcing/) projectile, could then point down, and two machines in a network game could choose differently. The Win32 and x64 release builds did so for the barrel. Now the arc always points up there.
