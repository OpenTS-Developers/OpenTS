---
key: Harvester
scope: global-rules
label: AI players
summary: The minimum IQ at which the AI replaces lost harvesters.
section: base-attacked#iq
see_also: [IQ, HarvesterUnit, BuildRefinery]
when_omitted:
  kind: value
  value: "3"
---

The AI normally builds a harvester before any other vehicle if it has fewer than two for each refinery. In missions and for the [easy AI](/systems/difficulty/), it does this only if it has fewer than one for each. If one of its harvesters finds no more Tiberium, the AI stops replacing them until a harvester finds some again, or until it has no harvester left.

Add your harvesters to [`HarvesterUnit`](/keys/harvesterunit/) and your refineries to [`BuildRefinery`](/keys/buildrefinery/), or the AI doesn't count them. The harvester's [`TechLevel`](/keys/techlevel/#scope-aircrafttype) can't be higher than the house's.
