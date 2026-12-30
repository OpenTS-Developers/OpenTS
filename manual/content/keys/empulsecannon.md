---
key: EMPulseCannon
summary: Makes the building fire its primary weapon when the player uses the EMP superweapon.
section: emp-pulse#emp-cannon
when_omitted:
  kind: value
  value: "no"
---

:::danger
The building needs a [`Primary`](/keys/primary/) weapon with a [`Projectile`](/keys/projectile/) and a [`Warhead`](/keys/warhead/#scope-weapontype), or the game crashes when it fires. The same happens if the animation `PULSBALL` is missing in `[Animations]`.
:::

The building only fires for the superweapon. It never attacks by itself, and the player can't order it to.

It first turns to the target, then plays the animation `PULSBALL` at its [firing position](/systems/weapons/#firing-position), and fires 32 frames later. You can't choose another animation.
