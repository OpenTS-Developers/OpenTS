---
key: TooBigToFitUnderBridge
summary: Draws the top of a tall vehicle further to the front while it is under a bridge or leaves a war factory.
section: unit-artwork#drawing-order
see_also: ["ZFudgeBridge", "ZFudgeColumn", "Turret"]
when_omitted:
  kind: value
  value: "no"
---

The top is the upper 32 pixels of the vehicle.

It only works on vehicles with [`Turret=yes`](/keys/turret/), and on voxel vehicles only if they have a model for the turret or barrel. It has no effect next to the pillars of a bridge.

Despite the name of this setting, the vehicle can still drive under bridges.
