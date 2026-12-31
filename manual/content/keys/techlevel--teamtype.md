---
key: TechLevel
scope: teamtype
label: Team types
summary: Does nothing. The tech level that an AI trigger needs comes from the units in its teams.
no_effect: true
when_omitted:
  kind: value
  value: "0"
---

The AI needs the [`TechLevel`](/keys/techlevel/#scope-aircrafttype) of [every unit](/systems/ai-team-production/#conditions) in the TaskForces.
