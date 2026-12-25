---
key: Retaliate
scope: armortype
label: Armor class default
see_also: ["BaseArmor", "Modifier"]
when_omitted:
  kind: value
  value: "yes"
---

`Retaliate=no` in an armor class's section stops objects from retaliating against attackers of the class, unless the warhead of the weapon they would use [gives the class](/keys/retaliate/#scope-warheadtype) `yes`.

```ini title="rules.ini"
[ArmorTypes]
0=decoy

[decoy]
Retaliate=no
```

A class with a [`BaseArmor`](/keys/basearmor/) does not use its own `Retaliate`. It takes the missing permission from the base instead.
