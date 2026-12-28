---
key: Level
scope: bullettype
label: Projectile level flight
summary: Whether a projectile explodes as soon as it leaves water and beach cells, and a homing one keeps its launch pitch.
see_also: [Torpedo, AN, AS, ROT, "system:projectile-flight"]
when_omitted:
  kind: value
  value: "no"
---

```ini title="rules.ini"
[MyTorpedo]   ; a homing projectile that travels only on water
ROT=8
Level=yes
AG=no
AN=yes
AS=yes
```

`Level=yes` makes a projectile travel over water like a torpedo, without the target and collision rules of [`Torpedo=yes`](/keys/torpedo/):

- A homing projectile, one with a nonzero [`ROT`](/keys/rot/#scope-bullettype), turns left and right toward its target but keeps the pitch it was launched with. It does not climb over hills or dive onto the target. [Steered flight](/systems/projectile-flight/#steered-flight) gives the full rule.
- The projectile explodes where it is as soon as it is over a cell whose [land type](/reference/enums/land-type/) is neither `Water` nor `Beach`.

The key keeps the launch pitch; it does not make the flight level. A shot leaves level unless its aim point is more than 200 leptons above or below the weapon's mounting, and a [`Voxel=yes`](/keys/voxel/) projectile leaves pointing straight up ([What the shot leaves with](/systems/projectile-flight/#what-the-shot-leaves-with)). A level launch keeps the projectile at the height it left the weapon, so the weapon's firing offset sets the height it travels at.

A homing level projectile arrives only when that height is within about twice its per-frame speed of the height of the point it aims at on the target. Its speed in leptons a frame is the weapon's [`Speed=`](/keys/speed/#scope-weapontype) times 256/100, rounded down and at most 255, so `Speed=16` gives 40 leptons and allows a height difference of about 80. A projectile outside that band passes over or under the target, and its flight ends by one of the other tests in [What ends a flight](/systems/projectile-flight/#what-ends-a-flight), such as its fuse.

A weapon whose `Speed=` is below `16` gives the projectile a launch phase, during which it cannot turn toward its target ([Steered flight](/systems/projectile-flight/#steered-flight)). A slow torpedo therefore runs straight along its launch heading until it reaches full speed.

The land-type test uses the same cells that make an object a [surface target](/systems/target-selection/#target-kinds), so a beach does not set off a level projectile on its way to a target standing there. Red Alert 2 tests the cell's tile instead, and its level projectiles explode at the first shore tile.

A level projectile fired from a cell of any other land type explodes on its first step. The key does not stop the projectile at objects in its path; [`Torpedo=yes`](/keys/torpedo/) does. A homing level projectile explodes only at its target, at the shore, or at any of the obstacles that stop every projectile. One with `ROT=0` flies a [ballistic arc](/systems/projectile-flight/#ballistic-flight) and, like any ballistic projectile, also explodes at an enemy object it passes within half a cell of.
