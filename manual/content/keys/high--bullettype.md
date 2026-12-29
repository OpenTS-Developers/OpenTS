---
key: High
scope: bullettype
label: Projectiles
summary: Lets the projectile fly past walls and other overlays that stop low projectiles.
section: projectile-flight#flying-over-walls
when_omitted:
  kind: value
  value: "no"
---

The projectile doesn't fly any higher.

With [`ROT=0`](/keys/rot/#scope-bullettype), it is still stopped by the third and 27th overlays in `[OverlayTypes]` (`GAWALL` and `NAWALL`). To get past them, it has to be more than about 1.5 height levels above the ground there.
