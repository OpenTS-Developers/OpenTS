---
key: SpecialAnimDamaged
summary: Replaces the first special animation of a building at yellow health or below.
section: building-animations#service-depot-animations
see_also: ["SpecialAnim", "ConditionYellow"]
when_omitted:
  kind: inherited
  note: The same as `SpecialAnim`.
---

A service depot always starts with the normal `SpecialAnim`. The damaged one only replaces it if the building is hit or repaired while it plays.
