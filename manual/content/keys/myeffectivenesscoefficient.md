---
key: MyEffectivenessCoefficient
summary: Makes a unit or building prefer or avoid targets that its weapon does a lot of damage to.
section: target-selection#target-preferences
when_omitted:
  kind: computed
  note: "The value of [`MyEffectivenessCoefficientDefault`](/keys/myeffectivenesscoefficientdefault/) in `[General]`."
---

Without this setting, the unit uses [`MyEffectivenessCoefficientDefault`](/keys/myeffectivenesscoefficientdefault/). `0` in `rules.ini` also works, but a map that has a section for the unit has to repeat the `0`, or the default is used there.
