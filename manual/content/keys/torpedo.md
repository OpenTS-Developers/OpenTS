---
key: Torpedo
summary: Whether a projectile is fired only at targets on water and explodes when it leaves water or reaches an object that is not friendly.
see_also: [Level, AN, AS, "system:projectile-flight", "system:target-selection"]
when_omitted:
  kind: value
  value: "no"
---

```ini title="rules.ini"
[MyTorpedoWeapon]
Projectile=MyTorpedo

[MyTorpedo]   ; a homing projectile that stays on water
ROT=8
Torpedo=yes
Level=yes     ; keeps the pitch it was launched with
AN=yes        ; may hit objects on the surface of the water
AS=yes        ; may also hit submerged objects
```

A weapon whose projectile is `Torpedo=yes` may be fired only at a target on water: a map cell whose [land type](/reference/enums/land-type/) is `Water`, or an object whose center is in such a cell and that is not on a bridge. A beach is not water here. The projectile must also allow the target's kind: [`AN`](/keys/an/) for a map cell or an object on the surface, [`AS`](/keys/as/) for a submerged object and [`AA`](/keys/aa/) for an object in the air. When `AN` is omitted, it follows [`AG`](/keys/ag/), which is `yes` by default. An object with no other weapon ignores every target that is not on water, as [When no weapon may hit a target](/systems/target-selection/#when-no-weapon-may-hit-a-target) describes.

In flight, a torpedo explodes in the first cell where one of these holds:

- The cell's land type is not `Water`. If the cell is also under a high bridge, the blast is at the center of the cell.
- The cell holds the torpedo's target, or an object that does not belong to the firer's house or an ally, whether or not `AN` and `AS` allow that object as a target. The blast is on the object that set the torpedo off, or at the center of the torpedo's cell when that object is a structure. An object on a bridge deck or in the air does not set it off.

A torpedo passes under a high bridge whose cells are `Water`. It explodes at a low bridge, because the shipped low bridge overlays make their cells `Road`.

A torpedo passes friendly objects only while it still has its firer. It [loses the firer](/systems/projectile-flight/#ballistic-flight) when the firer is destroyed or starts to cloak, and from then on it explodes at objects of its own side too. A slow torpedo from a submarine that dives again can therefore hit a friendly ship farther along its path.

The land type is tested wherever the torpedo is, so one fired from a cell that is not water explodes on its first step.

`Torpedo=yes` does not change how the projectile steers. A homing torpedo without [`Level=yes`](/keys/level/#scope-bullettype) climbs and dives like any other [steered projectile](/systems/projectile-flight/#steered-flight).
