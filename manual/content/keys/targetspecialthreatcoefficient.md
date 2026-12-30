---
key: TargetSpecialThreatCoefficient
summary: Makes a unit or building prefer or avoid targets with a high SpecialThreatValue.
section: target-selection#target-preferences
when_omitted:
  kind: computed
  note: "The value of [`TargetSpecialThreatCoefficientDefault`](/keys/targetspecialthreatcoefficientdefault/) in `[General]`."
---

It has no effect on targets without a [`SpecialThreatValue`](/keys/specialthreatvalue/).

Without this setting, the unit uses [`TargetSpecialThreatCoefficientDefault`](/keys/targetspecialthreatcoefficientdefault/). `0` in `rules.ini` also works, but a map that has a section for the unit has to repeat the `0`, or the default is used there.
