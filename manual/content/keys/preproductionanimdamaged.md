---
key: PreProductionAnimDamaged
summary: Replaces the pre-production animation of a building at yellow health or below.
section: building-animations#production-animations
see_also: ["PreProductionAnim", "ConditionYellow"]
when_omitted:
  kind: inherited
  note: The same as `PreProductionAnim`.
---

Only a Construction Yard starts with it. A refinery starts with the normal `PreProductionAnim`, and the damaged one only replaces it if the building is hit or repaired while it plays.
