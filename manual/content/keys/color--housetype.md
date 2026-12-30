---
key: Color
scope: housetype
label: Countries
summary: Color of this country's units and buildings in missions, also on the radar.
see_also: [Multiplay, Side]
when_omitted:
  kind: computed
  note: The first color in `[Colors]`.
---

In skirmish and multiplayer games, players have the color from the menu instead, and only `Neutral` and `Special` use this setting. For these two, `Grey` is shown as `LightGrey`.

A mission can give a house another color with [`Color`](/keys/color/#scope-house-per-scenario) in its section of the map.
