---
key: HomeCell
summary: The waypoint a single-player mission's view opens on and its bookmarks start at.
see_also: [AltHomeCell]
when_omitted:
  kind: value
  value: "98"
---

```ini title="map file"
[Basic]
HomeCell=98
```

The value is a waypoint number, not a cell number. It names an entry of the map's [`[Waypoints]`](/formats/scenario-waypoints/) section, and a single-player mission opens with the view centered on that waypoint's cell. All four view bookmarks start at the same cell, so pressing one before storing a position returns there. The default, `98`, is the number the game sets aside for the home waypoint.

If the map places no waypoint with this number, the engine places it at the center of the [playfield](/glossary/#playable-area) and opens the view there.

When a mission starts with global flag `0` set, the view opens on [`AltHomeCell`](/keys/althomecell/) and this key is not used.

In skirmish and multiplayer games, the view opens over the player's own starting objects, and this key does not move it.

:::danger[Keep the waypoint number between 0 and 32766]
The waypoint table holds numbers `0` through `32766`. A number outside that range is not a waypoint: the engine cannot place the center fallback for it, and the view then reads a waypoint that does not exist. A Release build crashes when it opens the view on this key, and a Debug build stops at a failed assertion instead.
:::
