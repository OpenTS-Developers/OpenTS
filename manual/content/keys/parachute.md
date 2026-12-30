---
key: Parachute
summary: The animation above units that an aircraft drops by parachute.
section: transports#parachutes
see_also: [BombParachute, ChuteSound, "system:drop-pods"]
when_omitted:
  kind: value
  value: none
---

Without it, the game crashes when an aircraft drops a passenger.

Units only fall slowly while the animation plays, and much faster after that. So give it a [`LoopCount`](/keys/loopcount/) in `art.ini` that lasts until they land, or `255` to repeat it endlessly. It ends anyway when the unit has landed.

[Drop pods](/systems/drop-pods/) don't use it.
