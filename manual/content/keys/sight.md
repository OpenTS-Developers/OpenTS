---
key: Sight
summary: How far a unit or building reveals the map around itself, in cells.
section: map-visibility#sight
see_also: [VeteranSight, EliteSight]
when_omitted:
  kind: value
  value: "0"
---

Set a whole number: decimals are dropped. Values above `10` work too.

With `0`, buildings, vehicles and infantry reveal nothing, and the shroud or the fog can cover them. Players then can't click on them, not even on a building that they still see in the fog. So give all of them at least `1`. For aircraft, `0` has [a use](/keys/aircraftfogreveal/).

Buildings see from the top cell of their foundation, not from the middle. A large building with a low `Sight` doesn't even reveal all of the ground it stands on.

Aircraft on the ground always see 1 cell.

When one of the player's units is hit from outside the range of its own weapon, it only [returns fire](/systems/target-selection/#returning-fire) if the attacker is within about its `Sight`.
