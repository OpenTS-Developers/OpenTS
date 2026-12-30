---
key: TiberiumWildlife
summary: Adds visceroids and other creatures to the Tiberium fields of a random map. Needs Firestorm.
section: map-generation#tiberium-and-veinholes
see_also: [Tiberium, TiberiumLayout, "system:tiberium"]
when_omitted:
  kind: value
  value: "0"
  note: No creatures.
---

Use a value from `1` to `50`. All values from `1` to `49` have the same effect: about two of five fields have several creatures, and the others normally none. With `50`, a few more fields can have one. Above `50`, the result is unreliable, and there can be fewer. In the dialog, **Lifeforms** sets it to `30`, but **Surprise Me** can also choose a value above `50`.

The creatures belong to `Neutral` and are only in the fields away from the start positions. Each one is a random choice from `JFISH`, `VISC_SML`, `VISC_LRG` and `DOGGIE`.
