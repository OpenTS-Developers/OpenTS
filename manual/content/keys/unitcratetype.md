---
key: UnitCrateType
summary: The vehicle that all unit crates give, instead of a random one.
section: crates#money-and-vehicles
when_omitted:
  kind: value
  value: none
---

The vehicle needs neither [`CrateGoodie=yes`](/keys/crategoodie/) nor the player's country in its [`Owner`](/keys/owner/).

It also replaces the free MCV and the free harvester. If a player who has lost the base or the last harvester should get help from crates, don't set `UnitCrateType`.
