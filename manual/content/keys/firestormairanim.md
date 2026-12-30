---
key: FirestormAirAnim
summary: Animation where an active firestorm wall destroys a unit or stops a projectile in the air.
section: laser-fences#animations
when_omitted:
  kind: value
  value: none
---

It appears at the position of the unit or projectile if this is more than 100 leptons above the ground. Otherwise, [`FirestormGroundAnim`](/keys/firestormgroundanim/) is used.

Don't set [`LoopCount=-1`](/keys/loopcount/) on the animation, or it never disappears.
