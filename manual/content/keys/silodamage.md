---
key: SiloDamage
summary: Shows how much Tiberium is in the building with a frame of its SpecialAnim.
section: harvesting#silos
see_also: ["Storage"]
when_omitted:
  kind: value
  value: "no"
---

The frame depends on the Tiberium in this building, not on everything that the player has stored:

| Tiberium in the building | `SpecialAnim` |
| --- | --- |
| less than 1/8 of its [`Storage`](/keys/storage/) | not shown |
| 1/8 to less than 3/8 | frame 1 |
| 3/8 to less than 5/8 | frame 2 |
| 5/8 or more | frame 3 |

The frames are counted from the [`Start`](/keys/start/) of the animation, which is frame 0 and never appears. Give the animation `Rate=0`, or it plays by itself and shows the wrong frame.

:::danger
Set a [`SpecialAnim`](/keys/specialanim/) that is listed in `[Animations]`. Without one, the game crashes as soon as the building is 1/8 full. `SpecialAnimDamaged` alone isn't enough.
:::
