---
key: Landable
summary: Lets players select and control the aircraft.
section: [aircraft-operations#setting-up-an-aircraft, aircraft-operations#reinforcement-aircraft]
see_also: ["Selectable", "Carryall", "Camera"]
when_omitted:
  kind: value
  value: "no"
---

With `yes`, players still can't control it if it has [`Selectable=no`](/keys/selectable/#scope-aircrafttype), or a `Primary` weapon with [`Camera=yes`](/keys/camera/).

With `no`, an aircraft that isn't in a team acts by itself when it has nothing to do in the air. It lands and unloads its passengers, or attacks enemies if it has a weapon and ammo.
