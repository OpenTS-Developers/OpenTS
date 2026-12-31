---
key: TargetStrengthCoefficient
summary: Makes a unit or building prefer healthy targets or damaged ones.
section: target-selection#target-preferences
when_omitted:
  kind: computed
  note: "The value of [`TargetStrengthCoefficientDefault`](/keys/targetstrengthcoefficientdefault/) in `[General]`."
---

Without this setting, the unit uses [`TargetStrengthCoefficientDefault`](/keys/targetstrengthcoefficientdefault/). `0` in `rules.ini` also works, but a map that has a section for the unit has to repeat the `0`, or the default is used there.
