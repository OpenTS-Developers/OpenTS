---
key: Wall
scope: warheadtype
label: Warheads
summary: Explosions with this warhead can damage walls and bridges, and crack ice.
section: warheads#walls-and-trees
see_also: ["Wood"]
when_omitted:
  kind: value
  value: "no"
---

For bridges, [`DestroyableBridges`](/keys/destroyablebridges/) has to allow it, and [`BridgeStrength`](/keys/bridgestrength/) determines how much they withstand.

The AI only looks for walls to attack with units and buildings whose primary weapon uses a warhead with `Wall=yes`. [`DestroyWalls`](/keys/destroywalls/) can turn this off for each difficulty level.
