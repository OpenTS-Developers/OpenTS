---
key: ForceFire
scope: warheadtype
label: Warhead permission
see_also: ["BaseArmor", "Verses"]
when_omitted:
  kind: context-dependent
  note: "Each armor class uses the permission of its BaseArmor or, with no base, its own ForceFire, which is yes unless set."
---

`ForceFire` lists `yes` or `no` for each [armor class](/reference/enums/armor/), in the same order as [`Verses`](/keys/verses/). At `no`, a weapon with this warhead never fires at an object of that class, even when a player orders it with the force-fire key.

```ini title="rules.ini"
[MyShellWH] ; example WarheadType
ForceFire=yes,yes,yes,no ; none, wood, light, heavy
ForceFire.plate=no       ; a class added in [ArmorTypes]
```

An object with a second weapon that may fire at the target uses that one. An object with none treats the target as one [no weapon may hit](/systems/target-selection/#when-no-weapon-may-hit-a-target): it gets no attack cursor, drops an order to attack it, does not pick it and does not retaliate against it.

Only firing at an object is forbidden:

- The warhead still damages an object of that class caught in an explosion aimed at something else.
- A map cell has no armor class, so an attack on the ground or on a wall is still allowed.

A `Verses` value never forbids firing. A weapon that deals `0%` to a class still fires at it unless `ForceFire` says `no`.

## Setting one class

`ForceFire.` followed by a class name sets one class. Write the name exactly as `[ArmorTypes]` registers it, including letter case, and the built-in names in lower case.

When one file gives a class both a list entry and a named key, the named key is used. A list in a later file, such as a map, replaces the value either of them set for each class it reaches. Classes past the end of the list, and entries that are neither `yes` nor `no`, keep the earlier value.
