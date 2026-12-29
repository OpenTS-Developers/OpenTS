---
key: AIWallDefenseCoefficient
scope: side
label: Sides
summary: Lets a harder AI of this side build more towers with a base defense in its wall.
section: ai-base-building#wall-towers
see_also: [AIWallDefense, AIWallTowers]
when_omitted:
  kind: computed
  note: "The first side uses [`GDIWallDefenseCoefficient`](/keys/gdiwalldefensecoefficient/). If that is missing, and for all other sides, it is `0`."
---

It is added to [`AIWallDefense`](/keys/aiwalldefense/) once for the easy, twice for the normal and three times for the hard AI. With `0`, the difficulty level doesn't matter.

If a later file, such as a map, sets [`GDIWallDefenseCoefficient`](/keys/gdiwalldefensecoefficient/), it replaces the value of the first side.
