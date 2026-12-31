---
key: Tunnels
summary: Tile set with the entrances of road tunnels.
see_also: [TrackTunnels, DirtTunnels, DirtTrackTunnels, MovementZone]
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

The four tiles are the entrances to the east, south, west and north, in this order. They need the [land type](/formats/theater-control/#land-types) `Tunnel` in their tile files. Units can only drive through a tunnel if the map has its route in the section `[Tubes]`. With a route, the tunnel works even without this setting.
