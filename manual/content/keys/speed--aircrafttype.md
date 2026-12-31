---
key: Speed
scope: aircrafttype
label: Units
summary: Top speed of the unit, from 0 to 100. Jumpjets in flight use the Speed in JumpjetControls instead.
section: movement-and-terrain#speed
see_also: ["Accelerates", "SpeedType"]
when_omitted:
  kind: value
  value: "0"
  note: The unit can't move.
---

For infantry, mechs and hover units, the value is about the distance per frame in hundredths of a cell. With `5`, they need about 20 frames for one cell.

The game rounds the speed down to whole leptons per frame, and a cell has 256 leptons. For very slow units, a small bonus, such as from veterancy, may have no effect.

[Levitating units](/systems/locomotors/) ignore this setting. Aircraft use the [`Airspeed`](/keys/airspeed/) of their country and difficulty instead of [`Groundspeed`](/keys/groundspeed/).
