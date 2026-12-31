---
key: MaxCharge
summary: Time that a mobile EMP needs to charge, in frames.
section: emp-pulse#mobile-emp
when_omitted:
  kind: value
  value: "0"
---

With `0`, the vehicle doesn't have to charge.

With [`PipScale=Charge`](/keys/pipscale/), the last pip can be filled shortly before the vehicle is fully charged, because the number of pips is rounded.
