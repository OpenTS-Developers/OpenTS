---
key: Underwater
summary: Whether an object of this type is submerged while it is cloaked.
see_also: [AS, Cloakable, Sinks, Wake, "system:target-selection", "system:cloaking"]
when_omitted:
  kind: value
  value: "no"
---

```ini title="rules.ini"
[MYSUB]   ; a UnitType registered in [VehicleTypes]
Naval=yes
Cloakable=yes
Underwater=yes
```

An object whose type sets `Underwater=yes` is a [submerged target](/systems/target-selection/#target-kinds) from the moment it starts to cloak until it has fully uncloaked, unless it is in the air. Only weapons whose projectile sets [`AS=yes`](/keys/as/) may hit it then, and such a projectile already in flight keeps the object as its target when it starts or finishes cloaking. While it is fully uncloaked it is a surface or land target like any other object. The key does not make the object cloak; [`Cloakable`](/keys/cloakable/) and the other sources of [cloaking](/systems/cloaking/) do that.

A vehicle of this type lays no [wake](/keys/wake/) while it moves on water, cloaked or not. When its type does not set [`Sinks`](/keys/sinks/), it explodes when destroyed on water instead of sinking.

The key is read for every infantry, vehicle, aircraft and structure type.
