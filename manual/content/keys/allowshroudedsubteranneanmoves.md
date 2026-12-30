---
key: AllowShroudedSubteranneanMoves
summary: Whether players can send subterranean units to a unit or building in the shroud, and set rally points there for them.
section: locomotors#subterranean-units
see_also: [MoveToShroud]
when_omitted:
  kind: value
  value: "no"
---

Orders to the ground don't depend on it: whether the unit can be sent to a place in the shroud is set by its [`MoveToShroud`](/keys/movetoshroud/). For a rally point in the shroud, both have to be `yes`, or new subterranean units ignore it.
