---
key: High
scope: overlaytype
label: Overlays
summary: Makes projectiles that fly low explode at this overlay.
section: projectile-flight#flying-over-walls
when_omitted:
  kind: value
  value: "no"
---

Set it on new walls, because [`Wall=yes`](/keys/wall/#scope-overlaytype) alone doesn't stop projectiles.

The third and 27th overlays in `[OverlayTypes]` (`GAWALL` and `NAWALL`) stop low projectiles with [`ROT=0`](/keys/rot/#scope-bullettype) even without it.
