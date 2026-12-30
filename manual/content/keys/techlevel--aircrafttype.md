---
key: TechLevel
scope: aircrafttype
label: Units and buildings
summary: The tech level that a player needs to build it. With -1, players can't build it.
section: production#tech-level
when_omitted:
  kind: value
  value: "255"
---

The default is higher than the tech level of any normal game, so players can't build a type without this setting.

Use `-1` for something that players should never be able to build, not a lower number. Everything below `-1` works like `0`. With `-1`, it can still appear in two ways:

- The AI can build it if it is a building in its [base plan](/systems/ai-base-building/).
- Vehicles and infantry can be among the units at the start of a skirmish or multiplayer game if they have [`AllowedToStartInMultiplayer=yes`](/keys/allowedtostartinmultiplayer/).
