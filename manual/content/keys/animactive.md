---
key: AnimActive
summary: "Frames of a building's main image while it builds, reloads a unit or launches a missile: first frame, count, and game frames for each."
section: building-animations#animated-main-image
see_also: ["AnimIdle", "AnimAux1", "AnimAux2"]
when_omitted:
  kind: value
  value: "0,1,0"
---

War factories and barracks don't use it. Give them a [`ProductionAnim`](/keys/productionanim/) instead.

With one of these settings, a missile silo never launches its missile:

- a delay above `0` with only one frame
- a turret or [`ChargeAnim=yes`](/keys/chargeanim/)
