---
key: Suicide
scope: weapontype
label: Suicide weapon
see_also: [DeleteOnSuicide]
when_omitted:
  kind: value
  value: "no"
---

`Suicide=yes` makes the firer destroy itself without firing the weapon. No shot goes out, so the weapon's own damage is never dealt.

On its own, the key makes the firer take damage equal to its maximum strength, which kills it with the usual death effects. This includes aircraft.

To make the firer damage what is around it, give its type [`Explodes=yes`](/keys/explodes/#scope-aircrafttype). The blast goes off where the firer stands, and the firer uses this weapon as soon as the target is within its [`Range`](/keys/range/#scope-weapontype). Keep that range shorter than the blast's radius, or the blast can miss the target. The blast's strength is set by the firer's type, and the blast uses the warhead of the firer's first weapon slot, so it uses this weapon's warhead only when this weapon is in that slot. Nothing destroyed the firer, so no house is credited with what the blast destroys.

[`DeleteOnSuicide=yes`](/keys/deleteonsuicide/) removes the firer outright instead, with no blast.
