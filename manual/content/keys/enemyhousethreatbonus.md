---
key: EnemyHouseThreatBonus
summary: How much units prefer targets that belong to the enemy of their owner.
section: base-attacked#enemies
see_also: ["system:target-selection"]
when_omitted:
  kind: value
  value: "0"
---

The number is added to the [score](/systems/target-selection/#target-preferences) of these targets, so it only matters where units choose their targets by score. Compare it with the numbers that you use for the other target preferences.

It also applies to the units of human players. Their enemy is normally the opponent who has recently done the most damage to their units and buildings.
