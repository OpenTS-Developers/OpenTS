---
key: Verses
summary: Damage percentages of the warhead, one for each armor type in a fixed order.
section: warheads#armor-types
see_also: ["Modifier", "BaseArmor", "Organic", "ForceFire", "PassiveAcquire", "Retaliate"]
when_omitted:
  kind: context-dependent
  note: "`100%`, unless the section of the armor type has a [`BaseArmor`](/keys/basearmor/) or [`Modifier`](/keys/modifier/)."
---

Infantry whose primary weapon does `0%` to `heavy` only looks for other infantry to attack, unless the warhead has [`Organic=no`](/keys/organic/).

With `0%`, targets close to the center of the explosion still take the [`MinDamage`](/keys/mindamage/#scope-warheadtype), which is `1` by default. `0%` also doesn't stop units from attacking this armor type. [`ForceFire`](/keys/forcefire/#scope-warheadtype) does that, and [`PassiveAcquire`](/keys/passiveacquire/#scope-warheadtype) stops only automatic attacks.

Together with settings such as [`VehicleModifier`](/keys/vehiclemodifier/), the percentages also influence [which weapon](/systems/weapons/#secondary-weapon) a unit uses, which targets it prefers, and how the AI rates its base defenses. A unit doesn't fire back with a weapon that does `0%` to the attacker.

A shorter list only changes the armor types at the start of the order. The others use the values of the earlier files. Don't leave out a value in the middle: in `100%,,50%`, `50%` is the second value, not the third.

Percentages are cut to whole numbers. If you need more precision, write `0.335` instead of `33.5%`.
