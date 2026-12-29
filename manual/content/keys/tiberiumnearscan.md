---
key: TiberiumNearScan
summary: How far a harvester looks for more Tiberium after it has emptied a cell, in cells.
section: harvesting#finding-tiberium
see_also: ["TiberiumFarScan"]
when_omitted:
  kind: value
  value: "6"
---

The value is rounded down to a whole number, and the range is one cell less. Below `2`, a harvester returns to a refinery after each cell.
