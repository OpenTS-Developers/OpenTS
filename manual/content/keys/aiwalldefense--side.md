---
key: AIWallDefense
scope: side
label: Sides
summary: Sets how many towers with a base defense the AI of this side builds in its wall.
section: ai-base-building#wall-towers
see_also: [AIWallDefenseCoefficient, AIWallTowers]
when_omitted:
  kind: computed
  note: "The first side uses [`GDIWallDefense`](/keys/gdiwalldefense/). If that is missing, and for all other sides, it is `0`."
---

This number doesn't depend on the difficulty level. It is part of a maximum, so a short wall can have fewer.

If a later file, such as a map, sets [`GDIWallDefense`](/keys/gdiwalldefense/), it replaces the value of the first side.
