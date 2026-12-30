---
key: HarvesterUnit
summary: List of all harvesters, for example so that the AI can replace lost ones.
section: harvesting#harvesters
see_also: ["Harvester"]
when_omitted:
  kind: value
  value: "none"
---

This list doesn't make a vehicle harvest. Only [`Harvester=yes`](/keys/harvester/#scope-unittype) does. But a harvester that isn't in the list isn't protected by the [harvester truce](/systems/harvesting/#harvester-truce). If the list is empty, the AI replaces no harvesters.

If the sides have different harvesters, list them all. The AI and unit crates use the first one whose [`Owner`](/keys/owner/) includes the country of the player who gets it, or the first in the list if there is none.
