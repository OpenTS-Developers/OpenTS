---
key: LaserFence
summary: Makes a building a section of the laser fence between two posts.
section: walls-and-gates#laser-fences
when_omitted:
  kind: value
  value: "no"
---

All posts use the first building in `[BuildingTypes]` with `LaserFence=yes`, so there can't be a different fence for each side.

The sections are buildings, so set a few more things on them:

- [`Selectable=no`](/keys/selectable/).
- [`LegalTarget=no`](/keys/legaltarget/), or units attack them without doing any damage.
- [`Repairable=no`](/keys/repairable/), or infantry with C4 can destroy them.
- [`BaseNormal=no`](/keys/basenormal/), or players can place new buildings next to the fence.
