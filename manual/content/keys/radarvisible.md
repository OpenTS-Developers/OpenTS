---
key: RadarVisible
summary: Always shows the unit or building on the radar of all players.
section: radar#visibility
see_also: [Invisible]
when_omitted:
  kind: value
  value: "no"
---

Players see it even under the shroud and while it is cloaked or underground. When it is cloaked or underground and an enemy senses it, there is no [radar event](/systems/radar/#radar-events) and no announcement by EVA.

It has no effect together with [`Invisible=yes`](/keys/invisible/) or [`InvisibleInGame=yes`](/keys/invisibleingame/).
