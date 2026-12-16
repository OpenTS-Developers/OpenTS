---
key: AA
summary: Allows the projectile to be fired at targets that are in the air.
see_also: [AG, AN, AS, "system:target-selection"]
when_omitted:
  kind: value
  value: "no"
---

`AA=yes` lets a weapon with this projectile hit [air targets](/systems/target-selection/#target-kinds). The test is on the target's height, not its type: an object is in the air once it is placed on the map and at least one terrain level above the ground beneath it. An aircraft in flight, a [`JumpJet=yes`](/keys/jumpjet/) infantry in flight and a vehicle lifted by a flying locomotor are all air targets. A hover vehicle never is. A landed aircraft is a land target that [`AG`](/keys/ag/) decides, or a surface target that [`AN`](/keys/an/) decides when it stands on water or a beach.

A weapon that may not hit a target is never fired at it, and an armed object none of whose weapons may hit a target ignores it: no scan picks it, the attack cursor is not shown, the object does not return its fire, and its current target is dropped once that target takes off. [When no weapon may hit a target](/systems/target-selection/#when-no-weapon-may-hit-a-target) gives the full rule and its exceptions.

The same projectile also limits how steeply the weapon can fire upward. When the firer is not itself airborne and the projectile is not [`Arcing=yes`](/keys/arcing/), a target is out of range if it is at least as high above the firer as it is away horizontally. `AA=yes` removes that limit.

An `AA=yes` projectile detonates as soon as it comes within half a cell of its target when that target is an aircraft, landed or not, or a `JumpJet=yes` infantry in flight.

With `AG=no` beside it and [`AN`](/keys/an/) omitted, the weapon is air-only: it fires at no object or map cell on land or water. The default pairing, `AA=no` with `AG=yes`, does the reverse: the weapon fires at no target in the air.

Automatic target scans also read this setting. A weapon slot whose projectile is `AA=yes` adds aircraft to the kinds of target the object looks for, unless [`AV=yes`](/keys/av/) on the same projectile limits the slot to vehicles. [What each kind of object considers](/systems/target-selection/#what-each-kind-of-object-considers) says when an object's weapons fill that list. `AV` has no effect on the firing test.
