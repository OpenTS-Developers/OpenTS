---
key: TilesInSet
summary: Number of tiles in this set.
section: [theaters#tile-sets, theaters#changing-tile-sets]
see_also: [LastTilesInSet, FileName, SetName]
when_omitted:
  kind: value
  value: "-1"
  note: The game ignores this tile set and all sets after it.
---

With `0`, the set is empty but still has its number. Without `TilesInSet` or with a negative number, the game ignores this tile set and all sets after it.

Don't set it higher than the number of tiles for which there are files. If a map uses a tile without a file, the game can crash.
