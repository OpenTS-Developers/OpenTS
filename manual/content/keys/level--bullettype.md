---
key: Level
scope: bullettype
label: Projectiles
summary: "Makes the projectile a torpedo: it only turns left and right, and explodes when it leaves water and beaches."
section: projectile-flight#torpedoes
see_also: [AN, AS, ROT]
when_omitted:
  kind: value
  value: "no"
---

The projectile explodes over every cell whose [land type](/reference/enums/land-type/) isn't `Water` or `Beach`. Fired from land, it normally explodes immediately.

To hit its target, the torpedo can fly above or below it by at most about twice the distance that it flies in one frame. With a `Speed` of `16`, it flies 40 leptons per frame, so the limit is 80 leptons.

Don't use a voxel for a torpedo: voxel projectiles start straight up, and with `Level=yes` they never turn down again.
