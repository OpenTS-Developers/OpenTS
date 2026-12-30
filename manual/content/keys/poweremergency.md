---
key: PowerEmergency
summary: Does nothing. The AI doesn't sell buildings to get more power.
no_effect: true
see_also: ["system:ai-base-building", "system:power"]
when_omitted:
  kind: value
  value: ".75"
---

In its own base plan, it [builds a power plant or turbine](/systems/ai-base-building/#power-plants) when the next building needs more power than it has left.
