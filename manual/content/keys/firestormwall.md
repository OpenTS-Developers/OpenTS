---
key: FirestormWall
summary: Makes the building a section of a firestorm wall.
section: laser-fences#setup
see_also: [FirestormWarhead, GDIFirestormGenerator]
when_omitted:
  kind: value
  value: "no"
---

Don't set [`Wall=yes`](/keys/wall/#scope-buildingtype) on the same building. Otherwise it turns into a normal wall when it is placed, or the game crashes. Use a foundation of 1x1. Larger sections only destroy units in one of their cells.
