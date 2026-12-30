---
key: Foundation
scope: buildingtype
label: Buildings
summary: The size of the building on the map, in cells.
section: base-adjacency#foundation
see_also: ["Bib", "BibShape", "Adjacent", "system:production"]
when_omitted:
  kind: value
  value: "1x1"
---

Use `4x3` for a building with [`WeaponsFactory=yes`](/keys/weaponsfactory/). With many other sizes, vehicles can leave it on the wrong side. Don't use `3x3Refinery` or `0x0` for barracks, hospitals and armories, because infantry may not be able to leave them.

If a building uses the `Image` of another one, you can still give it a different size: set `Foundation` in the `art.ini` section with the name of the building itself. This doesn't work for `1x1`, which has to be in the section of the `Image`.
