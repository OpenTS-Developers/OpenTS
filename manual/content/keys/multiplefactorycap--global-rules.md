---
key: MultipleFactoryCap
scope: global-rules
label: Global setting
summary: How many factories can change the build time through MultipleFactory.
section: production#several-factories
see_also: [MultipleFactory]
when_omitted:
  kind: value
  value: "0"
---

With `3`, a fourth factory no longer changes the build time. `1` turns [`MultipleFactory`](/keys/multiplefactory/) off.
