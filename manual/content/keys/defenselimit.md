---
key: DefenseLimit
summary: Does nothing. The number of base defenses depends on what the rest of the base costs.
no_effect: true
see_also: ["system:ai-base-building", MaximumBaseDefenseValue]
when_omitted:
  kind: value
  value: "40"
---

To change how many base defenses the AI builds, set [`AIBaseDefenseCoefficient`](/keys/aibasedefensecoefficient/) and [`AIBaseDefensePlaceholders`](/keys/aibasedefenseplaceholders/) for its side.
