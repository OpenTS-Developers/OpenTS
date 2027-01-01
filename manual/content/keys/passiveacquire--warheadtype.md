---
key: PassiveAcquire
scope: warheadtype
label: Warheads
summary: "A yes or no for each armor type: with no, units and buildings don't use this warhead to attack targets with that armor on their own."
section: warheads#targets-by-armor-type
see_also: ["BaseArmor", "Verses"]
when_omitted:
  kind: context-dependent
  note: "Each armor type uses the value of its [`BaseArmor`](/keys/basearmor/). Without one, it uses the `PassiveAcquire` in its own section, which is `yes` by default."
---

Units still attack these targets when a player, a trigger or their team orders it, when they fire back, and when the AI calls them to defend its base.

For a unit with two weapons, set `no` in both warheads. Which of them it would use can change with the distance and while a weapon reloads.

Lists and lines for a single armor type, such as `PassiveAcquire.heavy=no`, work as in [`ForceFire`](/keys/forcefire/#scope-warheadtype).
