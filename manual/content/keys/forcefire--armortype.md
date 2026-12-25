---
key: ForceFire
scope: armortype
label: Armor class default
see_also: ["BaseArmor", "Modifier"]
when_omitted:
  kind: value
  value: "yes"
---

`ForceFire=no` in an armor class's section stops every weapon from firing at objects of the class, except one whose warhead [gives the class](/keys/forcefire/#scope-warheadtype) `yes`.

```ini title="rules.ini"
[ArmorTypes]
0=ghost

[ghost]
ForceFire=no

[MyBeamWH] ; example WarheadType
ForceFire.ghost=yes ; the only warhead that may be fired at it
```

A class with a [`BaseArmor`](/keys/basearmor/) does not use its own `ForceFire`. It takes the missing permission from the base instead.
