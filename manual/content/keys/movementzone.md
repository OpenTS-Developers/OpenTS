---
key: MovementZone
summary: Determines where the pathfinding looks for a way for the unit, such as only on land or also across water.
section: movement-and-terrain#where-a-unit-can-go
when_omitted:
  kind: value
  value: "Normal"
---

:::danger
Only use the [values from the list](/reference/enums/movement-zone/). An unknown name isn't replaced by `Normal` and can crash the game.
:::

The value doesn't give the unit any abilities. With `Crusher`, a vehicle also needs [`Crusher=yes`](/keys/crusher/), and with `Destroyer`, a weapon that can destroy [walls](/systems/walls-and-gates/#wall-damage). `Subterannean` is for [subterranean units](/systems/locomotors/#subterranean-units), which also need the tunnel locomotor.

The default is `Normal` for infantry too, and it then goes around trees and rocks. With `Infantry` or `InfantryDestroyer`, it can walk past them if there is room in the cell.

Land with a `Wheel` percentage of `1%` or less is impassable with every value except `Subterannean` and `Fly`, even if the unit's own [`SpeedType`](/keys/speedtype/) has a higher percentage there. So give every type of land that any unit should cross a `Wheel` percentage of at least `2%`. Wheeled vehicles can then enter it too, but at `2%` only very slowly, and slow vehicles can get stuck.

Units also use their movement zone to [ignore targets](/systems/target-selection/) that they can't get to.
