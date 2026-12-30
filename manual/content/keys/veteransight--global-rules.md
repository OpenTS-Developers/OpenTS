---
key: VeteranSight
scope: global-rules
label: Global setting
summary: "How much farther units and buildings with the SIGHT ability can see: 1 doubles their sight, and 0 changes nothing."
section: veterancy#ability-bonuses
see_also: [Sight]
when_omitted:
  kind: value
  value: "1"
---

The result is rounded down to whole cells, so a small bonus may change nothing: with `.25`, a unit with a sight of 3 cells still sees 3 cells. An aircraft on the ground always sees one cell, whatever its rank is.
