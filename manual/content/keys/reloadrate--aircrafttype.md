---
key: ReloadRate
scope: aircrafttype
label: Aircraft
summary: Time that the aircraft needs to reload one round on a landing pad, in minutes at 15 fps.
section: aircraft-operations#landing-pads
see_also: ["system:repair"]
when_omitted:
  kind: inherited
  note: The aircraft uses ReloadRate from [General].
---

`0` and negative numbers use the global value.

It has no effect on the landing pad itself, or on vehicles and infantry. They [reload differently](/systems/weapons/#ammo).
