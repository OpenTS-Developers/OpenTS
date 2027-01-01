---
key: TargetLaserTime
summary: How long the sighting laser of a vehicle is visible after each shot, in frames.
section: action-lines#sighting-laser
see_also: [TargetLaser, TargetLaserColor]
when_omitted:
  kind: value
  value: "15"
---

Each shot restarts the timer. If the laser should stay visible while the vehicle keeps firing, set more frames than there are between two shots, which depends on the [`ROF`](/keys/rof/) of its weapon.

`0` or a negative number turns off the sighting lasers of all vehicles.
