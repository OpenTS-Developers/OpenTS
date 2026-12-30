---
key: PitchSpeed
summary: Share of its top speed that an aircraft has to exceed before it lowers its nose and rolls in turns.
section: aircraft-operations#flying
see_also: ["PitchAngle", "RollAngle"]
when_omitted:
  kind: value
  value: ".25"
---

With `0`, it does both as soon as it moves, and with `1`, never. To turn off only one of them, set [`PitchAngle`](/keys/pitchangle/) or [`RollAngle`](/keys/rollangle/) to `0` instead.

It has no effect on aircraft with [`IsDropship=yes`](/keys/isdropship/).
