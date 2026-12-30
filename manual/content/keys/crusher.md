---
key: Crusher
summary: Lets a vehicle crush infantry and everything else with Crushable by driving over it.
section: movement-and-terrain#crushing
see_also: ["AutoCrush", "TiltsWhenCrushes", "Crushable", "SpeedType"]
when_omitted:
  kind: value
  value: "no"
---

`Crusher=yes` also changes the default of [`SpeedType`](/keys/speedtype/) from `Wheel` to `Track`. If the vehicle has wheels, set `SpeedType=Wheel`.

The 1st overlay in `[OverlayTypes]` (`GASAND`) is special. It is normally the only wall of its owner and allies that the vehicle crushes. A vehicle with the drive locomotor and [`Accelerates=yes`](/keys/accelerates/) slows down to a fifth of its full speed or less while it crushes it.

A cloaked vehicle uncloaks when it crushes a unit.

An enemy [vehicle thief](/systems/capture/#vehicle-thieves) that is on the way to the vehicle isn't crushed, but steals it. Only trains crush the thief.
