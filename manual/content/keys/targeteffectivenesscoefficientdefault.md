---
key: TargetEffectivenessCoefficientDefault
summary: The default TargetEffectivenessCoefficient for all units and buildings.
section: target-selection#global-defaults
when_omitted:
  kind: value
  value: "0"
---

A map or another later file that changes this only affects units and buildings that have a section in the same file and whose [`TargetEffectivenessCoefficient`](/keys/targeteffectivenesscoefficient/) is still `0`. For all others, set the value in their own section.
