---
key: ProductionAnimDamaged
summary: Replaces the production animation of a building at yellow health or below.
section: building-animations#production-animations
see_also: ["ProductionAnim", "ConditionYellow"]
when_omitted:
  kind: inherited
  note: The same as `ProductionAnim`.
---

Only a Construction Yard starts with it. Other buildings start with the normal `ProductionAnim`, and the damaged one only replaces it if the building is hit or repaired while it plays.
