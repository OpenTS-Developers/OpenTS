---
key: MoveFlash
summary: Animation at the place where the player orders units to move.
section: eva-speech#feedback-for-orders
see_also: [YSortAdjust]
when_omitted:
  kind: value
  value: none
---

List the animation in `[Animations]`, or its settings in `art.ini` can be ignored.

It can have a sound ([`Report`](/keys/report/#scope-animtype)) and be followed by other animations ([`Next`](/keys/next/)). Settings that affect units or the ground, such as [`Damage`](/keys/damage/#scope-animtype) or [`Spawns`](/keys/spawns/), have no effect here.

It isn't played for a click on a unit or building. The animation is always where the player clicks, even if the units can't get there.
