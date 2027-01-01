---
key: Webby
summary: The projectile catches infantry in a web instead of doing damage.
section: warheads#webs
see_also: [WebDuration, WebDurationVariation, WebRadius, Particle, IsWebImmune]
when_omitted:
  kind: value
  value: "no"
---

:::danger
Set a [`Particle`](/keys/particle/) too, or the game crashes when the projectile explodes.
:::

The `Damage` of the weapon determines the animation from [`AnimList`](/keys/animlist/). Set it above `0`, or there is no animation.

The other `Web` settings are only read if `Webby=yes` is in the same file or in an earlier one. So if a map turns on `Webby`, repeat them there.

If a unit with [`Explodes=yes`](/keys/explodes/#scope-aircrafttype) has a warhead with `Webby=yes` on its primary weapon, its own explosion ignores [`WebRadius`](/keys/webradius/). It catches the infantry that it hits and damages everything else.
