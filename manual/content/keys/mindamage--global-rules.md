---
key: MinDamage
scope: global-rules
label: Global floor
see_also: [Verses, MaxDamage, Spread]
when_omitted:
  kind: value
  value: "1"
---

A target close to the blast loses at least this much strength from a hit that is not [forced](/keys/c4warhead/), unless [`MaxDamage`](/keys/maxdamage/) is lower. "Close" means fewer than four distance steps from the impact, where the warhead's [`Spread`](/keys/spread/#scope-warheadtype) sets the size of a step. Beyond that the damage can fall to zero. [How distance thins the damage](/systems/warheads/#how-distance-thins-the-damage) gives the distances.

A warhead that sets its own [`MinDamage`](/keys/mindamage/#scope-warheadtype) uses that value in place of this one.

The floor applies after the warhead's [`Verses`](/keys/verses/) entry, so even a `Verses` of `0%` deals this much to a close target. At `MinDamage=0` or below, a hit that the `Verses` entry reduces to zero stays at zero. [What the target loses](/systems/warheads/#what-the-target-loses) lists the full order of steps, ending with the [`MaxDamage`](/keys/maxdamage/) cap.

```ini title="rules.ini"
[CombatDamage]
MinDamage=10
```

:::caution[The floor also raises the low-power damage tick]
The [structure damage tick](/systems/power/#the-structure-damage-tick) deals 1 point at distance zero, so it deals at least the floor in force instead. With the floor at `10`, a power shortfall costs each affected structure ten strength per tick instead of one.
:::
