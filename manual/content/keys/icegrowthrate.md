---
key: IceGrowthRate
summary: Time between two steps in which ice grows, in minutes at 15 fps.
section: terrain#ice-growth
see_also: [IceSolidifyFrameTime, IceGrowthEnabled, IceCrackingWeight]
when_omitted:
  kind: value
  value: "1"
---

The first step happens at the start of the mission. `0` turns growth off, but cracks still freeze again.

Don't use a negative value or one between `0` and `.002`: ice then grows in every frame, which can slow down the game.

A cell doesn't freeze while there is a building with [`WaterBound=yes`](/keys/waterbound/#scope-buildingtype) in it, or a vehicle that can't enter the [land type](/systems/terrain/#land-types) `Ice`, such as a ship if `[Ice]` has `Float=0%`.
