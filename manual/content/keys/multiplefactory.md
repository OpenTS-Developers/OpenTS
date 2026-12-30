---
key: MultipleFactory
summary: Build time multiplier for each factory after the first one.
section: production#several-factories
when_omitted:
  kind: value
  value: "1"
---

The effect multiplies: with `.8`, the build time is about 80% with two factories and 64% with three. `0` has no effect, just like `1`.

Factories that are switched off are counted too.
