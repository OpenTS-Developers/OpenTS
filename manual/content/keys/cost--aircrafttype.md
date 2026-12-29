---
key: Cost
scope: aircrafttype
label: Units and buildings
summary: Cost in credits.
section: production#cost
when_omitted:
  kind: value
  value: "0"
---

The [build time](/systems/production/#build-time) also depends on `Cost`, and there is no other setting to change it for a single unit. With `0`, it is the shortest possible, 54 frames.

The [refund](/systems/production/#selling), the [repair](/systems/repair/) cost and the [experience](/systems/veterancy/#kills) for destroying the unit or building are calculated from `Cost` too.
