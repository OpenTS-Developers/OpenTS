---
key: MinimumRange
summary: "Minimum distance to the target, in cells."
section: weapons#minimum-range
see_also: ["Range", "ProjectileRange"]
when_omitted:
  kind: value
  value: "0"
---

`0` turns it off. Set it at least `0.34` lower than [`Range`](/keys/range/#scope-weapontype), or the weapon normally can't fire at units, because its actual range is a third of a cell shorter than `Range`.

Buildings, and units on the [`Sticky` mission](/reference/enums/mission/), abandon the target instead of backing off. Other units do the same if they don't find a place to fire from.
