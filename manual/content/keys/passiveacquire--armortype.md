---
key: PassiveAcquire
scope: armortype
label: Armor types
summary: Allows units and buildings to attack targets with this armor on their own, unless their warhead says otherwise.
section: warheads#targets-by-armor-type
see_also: ["BaseArmor", "Modifier"]
when_omitted:
  kind: value
  value: "yes"
---

An armor type with a [`BaseArmor`](/keys/basearmor/) ignores this setting. What applies to its base also applies to it.
