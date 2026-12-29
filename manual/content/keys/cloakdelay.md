---
key: CloakDelay
summary: How long a unit or building has to wait before it can cloak again, in minutes at 15 fps.
section: cloaking#cloaking
when_omitted:
  kind: value
  value: "0"
---

The wait starts when a unit is fully visible again. For buildings, it already starts when they begin to uncloak.

With `0` or less, there is no wait.

Every hit restarts it, even while the unit or building is visible, and so does healing by a weapon.
