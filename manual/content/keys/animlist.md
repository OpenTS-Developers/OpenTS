---
key: AnimList
summary: Explosion animations of the warhead, chosen by the damage.
section: warheads#explosion-animations
see_also: [EMEffect, Conventional, SplashList, C4Warhead, IonStormWarhead, DropPodWeapon]
when_omitted:
  kind: value
  value: none
---

With [`EMEffect=yes`](/keys/emeffect/), the animation is random.

:::danger
A weapon that [heals](/keys/damage/#scope-weapontype) 25 points or more needs a warhead without an `AnimList` and without [`Conventional=yes`](/keys/conventional/). Otherwise, it can crash the game.
:::
