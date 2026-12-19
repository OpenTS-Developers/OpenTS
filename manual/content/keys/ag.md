---
key: AG
summary: Allows the projectile to be fired at targets on land.
see_also: [AA, AN, AS, "system:target-selection"]
when_omitted:
  kind: value
  value: "yes"
---

`AG=yes` lets a weapon with this projectile hit [land targets](/systems/target-selection/#target-kinds): every object that is not in the air, not submerged and not on water or a beach, and every map cell whose land type is not `Water` or `Beach`. An object on a bridge deck over water is a land target, and so is a landed aircraft unless it stands on water or a beach. When [`AN`](/keys/an/) is omitted, this value also decides targets on water and beaches.

A weapon that may not hit a target is never fired at it, whether the player or the object chose the target, and it is never chosen over a slot that may. An armed object none of whose weapons may hit a target ignores it: no scan picks it, the attack cursor is not shown, and the object does not return its fire. Infantry that sabotages or captures a building is an exception, since it uses that building as a target without firing. [When no weapon may hit a target](/systems/target-selection/#when-no-weapon-may-hit-a-target) gives the full rule and its exceptions.

With `AA=no` beside it, which is the default, the weapon is ground-only. `AA=yes` with `AG=no` makes the air-only mirror.

Automatic target scans also read this setting. A weapon slot whose projectile is `AG=yes` adds infantry, vehicles and buildings to the kinds of target the object looks for, unless [`AV=yes`](/keys/av/) on the same projectile limits the slot to vehicles. [What each kind of object considers](/systems/target-selection/#what-each-kind-of-object-considers) says when an object's weapons fill that list.

The setting also gates the computer's wall targeting: a wall on dry land is worth nothing to an object whose first weapon's projectile is `AG=no`.
