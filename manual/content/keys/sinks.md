---
key: Sinks
summary: Whether a vehicle destroyed on water sinks instead of exploding.
see_also: ["ShipSinkingWeight", "Naval", "Underwater", "DeathFrames", "system:destruction-and-debris"]
when_omitted:
  kind: context-dependent
  note: A `Naval=yes` type whose `Weight` is at least the `[General]` `ShipSinkingWeight` sinks, unless it sets `Underwater=yes`. Any other type explodes.
---

```ini title="rules.ini"
[MYBOAT]   ; a UnitType registered in [VehicleTypes]
Naval=yes
Weight=2   ; below the stock ShipSinkingWeight of 3
Sinks=yes  ; sinks all the same
```

With `Sinks=yes`, a destroyed vehicle of this type sinks instead of playing its death explosion when **all of** these hold:

- its artwork declares no [`DeathFrames`](/keys/deathframes/), which make it a wreck whatever this key says;
- the cell it stands in has the `Water` [land type](/reference/enums/land-type/);
- it is not on a bridge.

With `Sinks=no`, the type explodes as usual even when it is naval and at or above [`ShipSinkingWeight`](/keys/shipsinkingweight/).

A vehicle that sinks is credited to its attacker and announced as lost when it is destroyed, the same as one that explodes. It then goes straight down and is removed a little over five seconds later. [Sinking vehicles](/systems/destruction-and-debris/#sinking-vehicles) describes what it does on the way down.

The key decides only what happens when the vehicle is destroyed. A vehicle that ice breaks under sinks according to its [movement zone](/reference/enums/movement-zone/), as [`IceBreakingWeight`](/keys/icebreakingweight/) describes, whatever this key says.
