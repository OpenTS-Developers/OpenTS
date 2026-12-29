---
key: Cyborg
summary: Infantry survives a killing hit once and then crawls on without legs.
section: capture#cyborgs
see_also: [Strength, BerzerkAllowed, ConditionRedSparkingProbability, CollateralDamageCoefficient, "system:emp-pulse"]
when_omitted:
  kind: value
  value: "no"
---

Set [`InfantryExplode`](/keys/infantryexplode/) in `[AudioVisual]`, or the game crashes when a cyborg loses its legs.

Cyborgs are the only infantry that an [EMP](/systems/emp-pulse/) disables. [`ImmuneToEMP=yes`](/keys/immunetoemp/) prevents this.
