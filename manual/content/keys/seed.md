---
key: Seed
summary: The number that a random map is made from. Another number gives another map.
section: map-generation#seed-files
see_also: [NumPlayers, Width, Height]
when_omitted:
  kind: value
  value: "-1"
  note: The same map as with `0`.
---

Negative numbers are the same as `0`, so `-1` always gives the same map too. In a map file with [`RandomMap=yes`](/keys/randommap/), `Seed` is ignored, and the map is normally different in each match.

The dialog has no control for the seed. **Surprise Me** changes it, but also nearly all other settings. To get another map with the same settings, save the map, change `Seed` in the file and load it again.

Even with the same `Seed`, a change to one setting can also change other parts of the map. More water, for example, can move the start positions.
