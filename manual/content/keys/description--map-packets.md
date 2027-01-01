---
key: Description
scope: map-packets
label: Map packs
summary: The name of the map in the skirmish and multiplayer map list.
section: starting-forces#map-packs
when_omitted:
  kind: value
  value: ""
  note: The map has no name in the list.
---

The name can have up to 43 bytes, and the rest is cut off. A letter with an accent uses at least two.

:::caution
Without a `Description`, or with a comma in it, the other players in a LAN game can't load the map.
:::
