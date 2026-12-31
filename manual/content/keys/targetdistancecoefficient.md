---
key: TargetDistanceCoefficient
summary: Makes a unit or building prefer or avoid targets that are out of range.
section: target-selection#target-preferences
when_omitted:
  kind: computed
  note: "The value of [`TargetDistanceCoefficientDefault`](/keys/targetdistancecoefficientdefault/) in `[General]`."
---

A negative number makes it prefer near targets. Among targets in the air that are in range, the distance doesn't matter.

For units that look for ground targets on the whole map, such as on the `Hunt` mission, start with a value close to `0`, such as `-0.04`. The distance of these targets counts about 256 times as much, even within range, so `-10` would outweigh all other preferences.

Without this setting, the unit uses [`TargetDistanceCoefficientDefault`](/keys/targetdistancecoefficientdefault/). `0` in `rules.ini` also works, but a map that has a section for the unit has to repeat the `0`, or the default is used there.
