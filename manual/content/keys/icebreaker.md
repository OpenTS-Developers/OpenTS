---
key: Icebreaker
summary: Makes a vehicle break the ice around every cell it reaches, whatever its weight.
see_also: ["IceBreakingWeight", "IceCrackingWeight", "MovementZone"]
when_omitted:
  kind: value
  value: "no"
---

```ini title="rules.ini"
[MYBREAKER]   ; a UnitType registered in [VehicleTypes]
Naval=yes
SpeedType=Float
MovementZone=Water
Icebreaker=yes
```

A vehicle with `Icebreaker=yes` breaks the ice each time it finishes entering a cell, in a theater whose [`IsIceGrowthEnabled`](/keys/isicegrowthenabled/) is `yes`. Its [`Weight`](/keys/weight/) plays no part. It breaks the same block as a vehicle at [`IceBreakingWeight`](/keys/icebreakingweight/): its own cell and three neighbors roughly in the direction it faces. The break fails in the same cases, when a cell of the block holds neither ice nor open water or when no cell of the block holds full or cracked ice. A vehicle on a bridge breaks nothing.

An icebreaker whose [movement zone](/reference/enums/movement-zone/) is `Amphibious`, `AmphibiousCrusher`, `AmphibiousDestroyer`, `Water` or `WaterBeach` stays afloat when the ice breaks. Any other icebreaker sinks with the ice it breaks.

Without the key, a vehicle whose movement zone is `Water` or `WaterBeach` never breaks or cracks ice, however heavy it is. Every other vehicle breaks or cracks ice by weight, as [`IceBreakingWeight`](/keys/icebreakingweight/) and [`IceCrackingWeight`](/keys/icecrackingweight/) describe.

A ship with the stock `[Ice] Float=0%` cannot enter ice, so it breaks only ice that lies next to the water it moves through. Its [per-step test](/systems/movement-and-terrain/#the-terrain-table) refuses ice cells, so its route never crosses an ice sheet.
