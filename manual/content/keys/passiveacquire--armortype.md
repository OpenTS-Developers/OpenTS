---
key: PassiveAcquire
scope: armortype
label: Armor class default
see_also: ["BaseArmor", "Modifier"]
when_omitted:
  kind: value
  value: "yes"
---

`PassiveAcquire=no` in an armor class's section stops objects from picking targets of the class by themselves, unless the warhead of the weapon they would use [gives the class](/keys/passiveacquire/#scope-warheadtype) `yes`.

```ini title="rules.ini"
[ArmorTypes]
0=decoy

[decoy]
PassiveAcquire=no
```

A class with a [`BaseArmor`](/keys/basearmor/) does not use its own `PassiveAcquire`. It takes the missing permission from the base instead.
