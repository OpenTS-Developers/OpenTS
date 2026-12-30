---
key: RollAngle
summary: How far an aircraft rolls to the side in turns, in degrees.
section: aircraft-operations#flying
see_also: ["PitchAngle", "PitchSpeed"]
when_omitted:
  kind: value
  value: "30"
---

Aircraft with [`IsDropship=yes`](/keys/isdropship/) never roll. With a negative value, others roll toward the outside of the turn.
