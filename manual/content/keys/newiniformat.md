---
key: NewINIFormat
summary: How the map file stores cells and overlays. Always 4 in new maps.
section: mission-settings#basic-settings
when_omitted:
  kind: value
  value: "0"
  note: "The oldest format."
---

Map editors write `4`. If the setting is missing or lower in such a map, the game reads it incorrectly:

- Below `4`, units, buildings, terrain objects and cell tags are in the wrong place or missing.
- Below `4`, the team mission [Move to cell](/mapping/missions/tmission-movecell/) uses the wrong cell, even in teams from `ai.ini`.
- Below `2`, all overlays are missing, such as Tiberium, walls and low bridges.

Lower numbers are only for old maps, which store [positions](/formats/scenario-objects/#old-maps) as Y × 128 + X. Waypoints don't depend on this setting.
