---
key: FlightLevel
scope: aircrafttype
label: Units
summary: How high the unit flies above the ground, in leptons. Only for units with the locomotor of aircraft.
section: aircraft-operations#flying
see_also: ["IsDropship", "SlowdownDistance"]
when_omitted:
  kind: value
  value: "-1"
  note: The unit uses FlightLevel from [General].
---

Only `-1` uses the global value. Set all others well above `104`, the height of one level, such as `250` or more. Below `104`, the game doesn't treat the aircraft as flying.

A high value makes takeoff and landing take longer. Aircraft usually climb half as fast with passengers or a vehicle on board, and they only start to move forward once they have gained some height.
