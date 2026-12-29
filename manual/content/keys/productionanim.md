---
key: ProductionAnim
summary: Animation that a building plays when a unit or building is finished, when a harvester has unloaded, or during a repair.
section: building-animations#production-animations
see_also: ["ProductionAnimDamaged", "ProductionAnimX", "ProductionAnimY", "ProductionAnimYSort", "ProductionAnimZAdjust", "PreProductionAnim", "ActiveAnim", "system:production"]
when_omitted:
  kind: value
  value: ""
---

Buildings that produce aircraft don't play it, and neither do hospitals and armories without [`Factory=InfantryType`](/keys/factory/).
