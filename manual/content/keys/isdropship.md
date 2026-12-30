---
key: IsDropship
summary: Makes an aircraft sink slowly and raise its nose before it lands.
section: aircraft-operations#dropships
see_also: ["SlowdownDistance", "PitchAngle", "FlightLevel", "Dock"]
when_omitted:
  kind: value
  value: "no"
---

It only changes how the aircraft flies and lands. To transport infantry, also set [`Passengers`](/keys/passengers/), and to transport vehicles, [`Carryall=yes`](/keys/carryall/).

It never lowers its nose or rolls in turns, and [`PitchSpeed`](/keys/pitchspeed/) has no effect.

:::danger
The animation `DROPLAND` plays shortly before it lands. Don't remove it from `[Animations]` in `rules.ini`, or the game crashes.
:::
