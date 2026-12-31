---
key: CrateMoneyBonus
scope: global-rules
label: Global setting
summary: Highest random amount added to the money from a crate, in credits.
section: crates#money-and-vehicles
see_also: [SoloCrateMoney]
when_omitted:
  kind: value
  value: "900"
---

With `0`, a money crate gives the amount set for `Money` in [`[Powerups]`](/formats/powerups/).

In missions, it only has an effect with [`SoloCrateMoney=0`](/keys/solocratemoney/).
