---
key: TechLevel
scope: house-per-scenario
label: Houses
summary: Tech level of the house in the mission, which limits what it can build.
section: mission-settings#mission-houses
when_omitted:
  kind: computed
  note: "The [number of the mission](/systems/campaign-progression/) in the campaign."
---

The house can build units and buildings with a [`TechLevel`](/keys/techlevel/#scope-aircrafttype) from `0` up to this number. It also limits which [AI triggers](/systems/ai-team-production/#conditions) the AI can use. With `0`, the house can't build anything that has a `TechLevel` of `1` or more.

In skirmish and multiplayer, the tech level of the players comes from the game options.
