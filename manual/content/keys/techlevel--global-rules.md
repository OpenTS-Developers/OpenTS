---
key: TechLevel
scope: global-rules
label: Skirmish and LAN games
summary: The tech level that is selected first in the skirmish menu and the LAN lobby.
section: starting-forces#default-options
when_omitted:
  kind: value
  value: "10"
---

Players can choose `1` to `10`. A lower or higher value is used for the match if the player doesn't move the slider.

Everyone in the match has the chosen tech level, including the AI. A [`TechLevel`](/keys/techlevel/#scope-house-per-scenario) for houses in the map is ignored.
