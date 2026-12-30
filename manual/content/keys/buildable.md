---
key: Buildable
summary: Allows buildings on a land type, and Tiberium to spread to it.
section: base-adjacency#ground
see_also: ["AllowTiberium"]
when_omitted:
  kind: value
  value: "no"
---

Vehicles with [`DeployToFire=yes`](/keys/deploytofire/) also only deploy to fire on land types with `Buildable=yes`.

To let players build on Tiberium, set `Buildable=yes` in `[Tiberium]` and [`BuildableOver=yes`](/keys/buildableover/) on the Tiberium overlays.
