---
key: Name
scope: multiplayer-maps
label: Multiplayer maps
summary: The name of the map in the skirmish and multiplayer map list, unless the map has a Description.
section: starting-forces#multiplayer-maps
see_also: ["Official"]
when_omitted:
  kind: value
  value: "No Name"
  note: "Without `Name`, the list can show the name of another map instead."
---

The name can have up to 43 bytes, and the rest is cut off. A letter with an accent uses at least two.

:::caution
Don't use a comma, or the other players in a LAN game can't load the map.
:::

Maps in a map pack use the [`Description`](/keys/description/#scope-map-packets) from the `.PKT` file instead.
