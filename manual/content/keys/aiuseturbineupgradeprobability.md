---
key: AIUseTurbineUpgradeProbability
summary: Chance that the AI upgrades a power plant instead of building a new one when it needs more power, from 0 to 1.
section: ai-base-building#power-plants
when_omitted:
  kind: value
  value: "1"
---

With `1`, it always builds the upgrade while it has a power plant with room for one, and with `0` never.
