---
key: LoopEnd
summary: Frame at which the loop goes back to LoopStart. It isn't shown itself. With Reverse, the first frame that is shown.
section: [animations#loops, animations#playing-backward]
see_also: ["LoopStart", "LoopCount", "End", "Reverse", "TurretAnim"]
when_omitted:
  kind: computed
  note: The value of `End`.
---

The default is only right with `Start=0`. With a higher [`Start`](/keys/start/), each pass except the last ends too early.

In the [`TurretAnim`](/keys/turretanim/) of a building with a [weapon that charges](/systems/weapons/#charging-weapons), `LoopEnd` is also the frame at which the weapon is fully charged.
