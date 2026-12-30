---
key: Armor
scope: housetype
label: Countries
summary: Divides the damage to this country's units and buildings in skirmish and multiplayer games. Higher means less damage.
section: countries#bonuses
see_also: [Verses]
when_omitted:
  kind: value
  value: "1.0"
---

With `1.25`, units and buildings take about 20% less damage. Always use a value above `0`. Damage that ignores armor, such as from C4, doesn't change.
