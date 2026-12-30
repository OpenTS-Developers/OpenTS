---
key: SpecialAnimThreeDamaged
summary: Replaces the third special animation of a building at yellow health or below.
section: building-animations#service-depot-animations
see_also: ["SpecialAnimThree", "SpecialAnim", "ConditionYellow"]
when_omitted:
  kind: inherited
  note: The same as `SpecialAnimThree`.
---

A service depot always starts with the normal `SpecialAnimThree`. The damaged one only replaces it if the building is hit or repaired while it plays.
