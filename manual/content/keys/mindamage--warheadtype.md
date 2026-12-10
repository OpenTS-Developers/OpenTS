---
key: MinDamage
scope: warheadtype
label: Warhead floor
see_also: [Verses, MaxDamage, Spread]
when_omitted:
  kind: inherited
  note: The MinDamage in the CombatDamage section of rules.ini.
---

This warhead's floor replaces the `[CombatDamage]` [`MinDamage`](/keys/mindamage/#scope-global-rules). A target close to the blast loses at least this much strength from a hit from this warhead that is not [forced](/keys/c4warhead/), unless [`MaxDamage`](/keys/maxdamage/) is lower. "Close" means fewer than four distance steps from the impact, where the warhead's [`Spread`](/keys/spread/#scope-warheadtype) sets the size of a step.

The floor applies after this warhead's [`Verses`](/keys/verses/) entry, so even a `Verses` of `0%` deals this much to a close target. At `MinDamage=0`, a hit that the `Verses` entry reduces to zero stays at zero. [What the target loses](/systems/warheads/#what-the-target-loses) lists the full order of steps, ending with the [`MaxDamage`](/keys/maxdamage/) cap.

```ini title="rules.ini"
[MyShellWH] ; a WarheadType registered in [Warheads]
MinDamage=5
```
