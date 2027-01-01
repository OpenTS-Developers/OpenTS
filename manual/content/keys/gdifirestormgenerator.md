---
key: GDIFirestormGenerator
summary: Building whose loss switches off its owner's firestorm walls.
section: laser-fences#switching-off
see_also: [FirestormWall]
when_omitted:
  kind: value
  value: none
---

You normally don't need this setting, because the walls go off anyway when the player loses the last building that gives the superweapon.

It helps if several types of buildings give the superweapon, or if the superweapon has [`IsPowered=no`](/keys/ispowered/). If another working building still gives the superweapon, the player can switch the walls on again immediately.
