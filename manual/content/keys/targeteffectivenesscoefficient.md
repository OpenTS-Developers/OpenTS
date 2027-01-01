---
key: TargetEffectivenessCoefficient
summary: Makes a unit or building prefer or avoid targets that can do a lot of damage to it.
section: target-selection#target-preferences
when_omitted:
  kind: computed
  note: "The value of [`TargetEffectivenessCoefficientDefault`](/keys/targeteffectivenesscoefficientdefault/) in `[General]`."
---

The sign is reversed for enemies that are already aiming at the unit. With a negative number, the unit avoids dangerous enemies, but prefers the ones that attack it.

It makes no difference for targets without a weapon.

Without this setting, the unit uses [`TargetEffectivenessCoefficientDefault`](/keys/targeteffectivenesscoefficientdefault/). `0` in `rules.ini` also works, but a map that has a section for the unit has to repeat the `0`, or the default is used there.
