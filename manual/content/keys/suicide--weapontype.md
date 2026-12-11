---
key: Suicide
scope: weapontype
label: Suicide weapon
see_also: [DeleteOnSuicide]
when_omitted:
  kind: value
  value: "no"
---

`Suicide=yes` makes the firer destroy itself as it fires the weapon, and the shot still goes out. A firer in limbo is unaffected.

On its own, the key makes the firer take damage equal to its maximum strength, which kills it with the usual death effects. This includes aircraft.

[`DeleteOnSuicide=yes`](/keys/deleteonsuicide/) removes the firer outright instead.
