---
key: FirestormGroundAnim
summary: Animation on a section of an active firestorm wall that destroys a unit or stops a projectile near the ground.
section: laser-fences#animations
when_omitted:
  kind: value
  value: none
---

:::danger
Set this animation, or the game crashes when the wall stops something near the ground.
:::

It is used up to 100 leptons above the ground, and [`FirestormAirAnim`](/keys/firestormairanim/) higher up.

Don't set [`LoopCount=-1`](/keys/loopcount/) on the animation, or it never disappears.
