---
key: Disableable
summary: Does nothing. Use ImmuneToEMP or Powered instead.
no_effect: true
see_also: ["system:emp-pulse", "system:power", Powered]
when_omitted:
  kind: value
  value: "yes"
---

[`ImmuneToEMP=yes`](/keys/immunetoemp/) protects a building from EMPs. With [`Powered=no`](/keys/powered/), the building normally works even during low power.
