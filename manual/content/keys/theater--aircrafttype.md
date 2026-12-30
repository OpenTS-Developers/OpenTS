---
key: Theater
scope: aircrafttype
label: Buildings and other objects
summary: Uses different artwork in each theater, from files such as .TEM and .SNO instead of .SHP.
section: unit-artwork#theaters
see_also: ["NewTheater", "Image", "Voxel"]
when_omitted:
  kind: value
  value: "no"
---

It works for buildings, overlays, smudges, trees, rocks, projectiles and particles. Don't set it on units: they use the same file in every theater.

Don't set an [`Image`](/keys/image/) on trees, rocks and smudges with `Theater=yes`. Depending on the theater of the previous map, the game may look for a file with their ID instead.
