---
key: IceBreakingWeight
summary: Vehicle weight at or above which crossing ice breaks it open into water.
see_also: [IceCrackingWeight, Icebreaker, Weight, IceCrackSounds]
when_omitted:
  kind: value
  value: "4"
---

```ini title="rules.ini"
[General]
IceBreakingWeight=6

[MYHVYTNK]  ; synthetic UnitType
Weight=6    ; equal to the threshold, so it breaks the ice
```

A vehicle whose [`Weight`](/keys/weight/) is at or above this value breaks the ice it drives onto. The test runs each time a vehicle finishes entering a cell, and only in a theater whose [`IsIceGrowthEnabled`](/keys/isicegrowthenabled/) is `yes`. Infantry and aircraft never break ice, however heavy. A vehicle on a bridge over the ice is exempt.

The vehicle is tested in this order:

1. With [`Icebreaker=yes`](/keys/icebreaker/), it breaks the ice whatever its weight.
2. With a [movement zone](/reference/enums/movement-zone/) of `Water` or `WaterBeach`, it leaves the ice alone however heavy it is.
3. At or above this value, it breaks the ice.
4. Otherwise, at or above [`IceCrackingWeight`](/keys/icecrackingweight/), it cracks the ice.
5. Otherwise, the ice is left alone.

Breaking affects a two-by-two block of cells: the cell the vehicle is in and three neighbors roughly in the direction it faces. Nothing happens, and the vehicle drives on, when any cell of the block holds neither ice nor open water, or when no cell of the block holds full or cracked ice. The thin edge pieces of an ice sheet count as open water, so a block of open water and edge pieces never breaks. Otherwise all four cells become open water, and the ice around them is redrawn to match.

Objects on the block are affected by type:

- Vehicles start sinking and are stunned, unless their movement zone is `Amphibious`, `AmphibiousCrusher`, `AmphibiousDestroyer`, `Water` or `WaterBeach`. A vehicle in one of those zones stays afloat.
- Infantry and aircraft are removed. Each one fires the destroyed events of any trigger attached to it.

Every object that sinks or is removed leaves a [`Wake`](/keys/wake/) animation. The vehicle that broke the ice is one of the objects on the block, so it sinks with the ice unless its movement zone is one of those five. [Sinking vehicles](/systems/destruction-and-debris/#sinking-vehicles) describes what a sinking vehicle does.
