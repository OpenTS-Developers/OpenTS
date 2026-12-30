---
key: TiberiumFarScan
summary: How far a harvester looks for Tiberium when it sets out, in cells.
section: harvesting#finding-tiberium
see_also: ["TiberiumNearScan"]
when_omitted:
  kind: value
  value: "32"
---

If a harvester finds no Tiberium in this range, it stops and switches to the `Guard` mission. When this happens to even one harvester of an AI player, that AI never replaces lost harvesters again, and its harvesters that stop don't start again. So choose a range that reaches from the refineries to the Tiberium fields.

In skirmish and multiplayer, the AI chooses at random among all fields in range, but it is more likely to choose nearby fields and those with more valuable Tiberium. With a higher `TiberiumFarScan`, its harvesters can drive farther away even when there is Tiberium nearby.

The value is rounded down to a whole number, and the range is one cell less. Below `2`, a harvester only finds Tiberium in the cell where it stands.
