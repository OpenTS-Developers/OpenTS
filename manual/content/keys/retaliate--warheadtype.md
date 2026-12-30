---
key: Retaliate
scope: warheadtype
label: Warheads
summary: "A yes or no for each armor type: with no, units and buildings don't use this warhead to fire back at attackers with that armor."
section: warheads#targets-by-armor-type
see_also: ["BaseArmor", "Verses"]
when_omitted:
  kind: context-dependent
  note: "Each armor type uses the value of its [`BaseArmor`](/keys/basearmor/). Without one, it uses the `Retaliate` in its own section, which is `yes` by default."
---

Unless [`PassiveAcquire`](/keys/passiveacquire/#scope-warheadtype) is `no` too, units can still attack the same enemy when they look for targets by themselves.

For a unit with two weapons, set `no` in both warheads.

Lists and lines for a single armor type, such as `Retaliate.heavy=no`, work as in [`ForceFire`](/keys/forcefire/#scope-warheadtype).
