---
key: EliteAbilities
summary: Abilities that a unit or building gets when it becomes elite, in addition to those it has as a veteran.
section: veterancy#abilities
when_omitted:
  kind: value
  value: ""
---

Units and buildings only become elite if [`VeteranCap`](/keys/veterancap/) is `2` or more. The default is `1`.

In a map or another file that is loaded later, the list replaces the earlier one. An empty value doesn't: write `EliteAbilities=none` to remove them. Elites still have those in `VeteranAbilities`.

Give the ability `C4` only to infantry. With it, a player's vehicles and aircraft no longer fire back at buildings.
