---
key: ROF
scope: weapontype
label: Weapons
summary: Frames between two shots or bursts.
section: weapons#rate-of-fire
see_also: [Burst, IsSonic, VeteranROF, Ammo]
when_omitted:
  kind: value
  value: "0"
---

With `0`, the weapon fires nearly every frame.

Infantry fire once each time their firing animation plays, so a value shorter than the animation doesn't make them fire faster.

Sonic weapons, railguns, fire and spark weapons normally reload in exactly this time. No random frames are added, and difficulty, country and rank have no effect. They also can't fire again before the effect of the last shot has ended.

Buildings with more than one round of [`Ammo`](/keys/ammo/) left ignore `ROF` and fire nearly every frame. If a building has to [charge](/systems/weapons/#charging-weapons), the charge time is added to `ROF`.
