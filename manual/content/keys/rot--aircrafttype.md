---
key: ROT
scope: aircrafttype
label: Units and buildings
summary: How fast this vehicle, aircraft or turret turns. Higher is faster, and 0 turns immediately.
section: movement-and-terrain#turning
when_omitted:
  kind: value
  value: "0"
---

The value is how far it turns in each game frame, in 1/256 of a full turn. So it needs about `128 / ROT` frames to turn around. Values above `127` count as `127`.

The turret of a vehicle turns at the same rate as the vehicle itself. Buildings only use `ROT` for their turret.
