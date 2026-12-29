---
key: SurvivorDivisor
scope: side
label: Sides
summary: Sets how many infantry units get out of this side's destroyed or sold buildings. Higher means fewer.
section: destruction-and-debris#building-survivors
see_also: ["system:capture", SurvivorRate, Crewed]
when_omitted:
  kind: inherited
  note: The `SurvivorDivisor` in `[General]`.
---

`0` turns off the survivors of buildings for this side. To use the value in `[General]` again, set `-1`, not `<none>`, which works like `0`.
