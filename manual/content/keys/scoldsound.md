---
key: ScoldSound
summary: Played when no more units can be added to a build queue, or a list in the sidebar can't be scrolled any further.
section: sound-effects#interface-sounds
see_also: ["system:production"]
when_omitted:
  kind: value
  value: "none"
---

While a unit is in production, ordering another one plays the sound if the [queue is full](/keys/maximumqueuedobjects/) or the new one would be above its [`BuildLimit`](/keys/buildlimit/). Buildings can't be queued and don't play it.

The mouse wheel and the hotkeys that scroll both lists only play it when neither list can move.

It isn't played when a unit can't get to its destination.
