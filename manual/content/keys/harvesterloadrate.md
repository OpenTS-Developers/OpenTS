---
key: HarvesterLoadRate
summary: How long a harvester takes to collect one unit of Tiberium.
section: harvesting#harvesting-and-unloading-speed
see_also: ["HarvesterDumpRate"]
when_omitted:
  kind: value
  value: "2"
---

A harvester collects one unit every `9 × HarvesterLoadRate + 1` frames. Set at least `1`: with `0`, it collects one unit and then stands on the Tiberium forever.

Vein harvesters collect a whole cell at once, and then wait about three times as long.
