---
key: MinDamage
scope: global-rules
label: Global floor
see_also: [Verses, MaxDamage, Spread]
when_omitted:
  kind: value
  value: "1"
---

`MinDamage` sets the floor for unforced hits fewer than four distance steps from the impact, and for every such hit from a warhead with [`CellSpread`](/keys/cellspread/). A warhead with a nonnegative [`MinDamage`](/keys/mindamage/#scope-warheadtype) uses its own floor. [`MaxDamage`](/keys/maxdamage/) can cap the result below the floor.

See [What the target loses](/systems/warheads/#what-the-target-loses) for the order of the armor adjustment, distance thinning, and damage limits.

```ini title="rules.ini"
[CombatDamage]
MinDamage=10
```
