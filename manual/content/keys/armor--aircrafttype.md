---
key: Armor
scope: aircrafttype
label: Units, buildings, terrain objects and walls
summary: Armor type. It determines how much damage each warhead does to the unit, building or overlay.
section: warheads#armor-types
see_also: [Verses, Wood, Immune]
when_omitted:
  kind: context-dependent
  note: "`none`, but `wood` for terrain objects, such as trees."
---

Armor types other than `none`, `wood`, `light`, `heavy` and `concrete` have to be [added](/formats/rules-registries/#armor-types) first. Otherwise, the unit or building gets `none`.

For walls, it only matters whether the armor type is `wood`, because [`Verses`](/keys/verses/) doesn't apply to them. Walls with `wood` can also be damaged by warheads with [`Wood=yes`](/keys/wood/). Terrain objects can only catch fire with `wood`. A new armor type based on `wood` doesn't work for either.
