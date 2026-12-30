---
key: Elite
summary: The weapon that a unit or building fires instead of its primary weapon once it is elite.
section: veterancy#elite-weapon
when_omitted:
  kind: value
  value: none
  note: Elites use their primary weapon.
---

It fires from the same position as the primary weapon, set by [`PrimaryFireFLH`](/keys/primaryfireflh/), [`PBarrelLength`](/keys/pbarrellength/) and [`PBarrelThickness`](/keys/pbarrelthickness/). Everything else comes from the section of the elite weapon, so a laser needs its colors there too.

If a building has an [upgrade](/systems/base-adjacency/#upgrades) with a `Primary`, it fires that weapon at every rank. On the upgrade itself, `Elite` has no effect.
