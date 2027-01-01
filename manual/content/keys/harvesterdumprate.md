---
key: HarvesterDumpRate
summary: How long a harvester takes to unload one unit of Tiberium, in minutes at 15 fps.
section: harvesting#harvesting-and-unloading-speed
see_also: ["HarvesterLoadRate", "Storage"]
when_omitted:
  kind: value
  value: ".016"
---

In frames, the time is the value multiplied by 900 and rounded up. With `0`, a harvester unloads one unit each frame.

Vein harvesters unload at the same rate.
