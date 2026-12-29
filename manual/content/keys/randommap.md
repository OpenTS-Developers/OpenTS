---
key: RandomMap
summary: Makes a map file use random terrain instead of its own.
section: map-generation#map-files
see_also: [Seed, NumPlayers, FreeRadar]
when_omitted:
  kind: value
  value: "no"
---

The generator replaces these settings of the map file:

- `Theater`, `Size`, `LocalSize`, `Level` and `Fill` in `[Map]`
- `Ambient`, `Red`, `Green`, `Blue`, `Ground` and `Level` in `[Lighting]`
- The start positions in `[Waypoints]`

The sections `[Spawn1]` to `[Spawn8]` are ignored. The rest of the file works as on any other map, including rules, triggers and teams. Only the local variables are replaced if [`UseTransitions=yes`](/keys/usetransitions/).

If the map should be the same in every match, use a [map seed file](/formats/map-seed/) instead. There you don't need `RandomMap=yes`.

This setting is for skirmish and multiplayer. In a mission, the player always gets the first country in `[Houses]` of `rules.ini`, with tech level `0`, and the map file needs its own `[Houses]`.
