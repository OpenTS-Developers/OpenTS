---
key: MaxDC
summary: Time between two hits of gas or a flame, in frames.
section: [particle-systems#gas, firing-geometry#flames]
see_also: ["Damage", "Warhead", "FinalDamageState", "MaxEC"]
when_omitted:
  kind: value
  value: "0"
---

Always set it: with the default of `0`, the particle does no damage.

The first hit also comes after this time. If it is longer than [`MaxEC`](/keys/maxec/), some particles disappear before they do any damage.
