---
key: WeaponsFactory
summary: Makes vehicles drive out of the building through a door instead of appearing beside it.
section: production#vehicles
when_omitted:
  kind: value
  value: "no"
---

Only use it with `Foundation=4x3`, and never with `1x1`. The place where vehicles appear and the exit are fixed, and [`ExitCoord`](/keys/exitcoord/) doesn't move them. With another foundation, vehicles may not leave the building correctly.

Units that stand in front of the door are ordered to move away. The next vehicle can only leave when the door is closed again.
