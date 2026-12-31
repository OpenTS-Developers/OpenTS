---
key: LastTilesInSet
summary: Number of tiles that this set had when existing maps were made with it.
section: theaters#changing-tile-sets
see_also: [TilesInSet]
when_omitted:
  kind: value
  value: "-1"
  note: Maps aren't corrected for this set.
---

This only corrects the tiles of the sets after this one, so new tiles have to be at the end of the set. Use `0` for a set that you have inserted, and correct the numbers of the [special tile sets](/systems/theaters/#special-tile-sets) after it by hand.

If the set has fewer tiles than before, maps that use the removed tiles show other ground there. Saved games aren't corrected.
