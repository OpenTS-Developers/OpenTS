---
key: IsIceGrowthEnabled
scope: theater
label: Theaters
summary: Lets ice crack, break, freeze again and grow in this theater.
section: theaters#snow-and-ice
see_also: [IsArctic, IceGrowthEnabled, IceGrowthRate]
when_omitted:
  kind: context-dependent
  note: "`yes` for `SNOW`, `no` for all others."
---

With `no`, ice never changes, and [`IceGrowthEnabled`](/keys/icegrowthenabled/) in a map has no effect.

With `yes`, the control file needs all three ice sets with 64 tiles each. Otherwise, the game treats other tiles as ice and can crash.
