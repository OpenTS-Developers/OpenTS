---
key: SpeedType
summary: Chooses which percentage of each land type applies to the vehicle, for its speed and for the terrain that it can enter.
section: movement-and-terrain#where-a-unit-can-go
see_also: ["Crusher", "MovementZone", "TrackedUphill", "WheeledUphill", "Speed"]
when_omitted:
  kind: context-dependent
  note: "`Track` with `Crusher=yes`, otherwise `Wheel`."
---

The percentage only changes the speed of vehicles with the drive or ship [locomotor](/systems/locomotors/), and of subterranean units while they drive. For all others, such as hover units, it only matters whether it is `0`.

The default is `Track` for vehicles with [`Crusher=yes`](/keys/crusher/) and `Wheel` for all others. If a map changes `Crusher`, `SpeedType` doesn't change with it.

Only use the [values from the list](/reference/enums/speed-type/). An unknown name isn't replaced by the default, and can crash the game.
