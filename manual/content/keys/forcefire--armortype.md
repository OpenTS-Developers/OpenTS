---
key: ForceFire
scope: armortype
label: Armor types
summary: Allows weapons to fire at targets with this armor, unless their warhead says otherwise.
section: warheads#targets-by-armor-type
see_also: ["BaseArmor", "Modifier"]
when_omitted:
  kind: value
  value: "yes"
---

If only a few warheads should be able to attack an armor type, set `no` here and allow it in these warheads with a setting such as `ForceFire.plate=yes`.

An armor type with a [`BaseArmor`](/keys/basearmor/) ignores this setting. What applies to its base also applies to it.
