---
key: TiberiumHeal
scope: aircrafttype
label: Units and buildings
summary: The unit heals while it is on Tiberium. Buildings don't heal this way.
section: tiberium#tiberium-healing
when_omitted:
  kind: value
  value: "no"
---

When a unit or building with `TiberiumHeal=yes` is destroyed, some Tiberium appears on up to five of the cells around it, if it [can spread there](/systems/tiberium/#terrain). It is always the first type in `[Tiberiums]`. This doesn't happen for units that only have the veteran ability `TIBERIUM_HEAL`.
