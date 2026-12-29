---
key: NewTheater
scope: aircrafttype
label: Overlays, projectiles and particles
summary: Uses another file in each theater, with a different second letter in its name. For overlays, projectiles and particles.
section: unit-artwork#theaters
see_also: ["Theater", "Image", "Voxel"]
when_omitted:
  kind: value
  value: "no"
---

Don't set it on units, which use the same file in every theater. For trees, rocks and smudges, use [`Theater`](/keys/theater/). [Buildings](/systems/building-animations/) use the letter even without `NewTheater`, but only load a [voxel turret](/systems/building-turrets/#voxel-turrets) with `NewTheater=yes`.

The letter is only changed if it already is the [`ImageLetter`](/keys/imageletter/) of a theater, `T` or `A` by default. So `GAFENC` has another file in temperate, but `CITY01` is used everywhere.

If you also set [`Theater=yes`](/keys/theater/), `NewTheater` is ignored.
