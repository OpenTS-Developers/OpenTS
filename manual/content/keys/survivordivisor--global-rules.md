---
key: SurvivorDivisor
scope: global-rules
label: Global default
summary: Sets how many infantry units get out of destroyed or sold buildings, for sides that don't set their own. Higher means fewer.
section: destruction-and-debris#building-survivors
see_also: ["system:capture", SurvivorRate, Crewed]
when_omitted:
  kind: value
  value: "100"
---

`0` turns off the survivors of buildings for all sides that don't have their own value. Vehicles don't use it.
