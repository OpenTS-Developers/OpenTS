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
[`C4Warhead`](/keys/c4warhead/), [`IonStormWarhead`](/keys/ionstormwarhead/) and the warhead of the [`DropPodWeapon`](/keys/droppodweapon/) need at least one animation, or some of their explosions crash the game. The same happens if they have an animation but do no damage, so don't set [`IonLightningDamage`](/keys/ionlightningdamage/) or the `Damage` of the `DropPodWeapon` to `0`.

A weapon that [heals](/keys/damage/#scope-weapontype) 25 points or more needs a warhead without an `AnimList` and without [`Conventional=yes`](/keys/conventional/). Otherwise, it can crash the game.
:::
