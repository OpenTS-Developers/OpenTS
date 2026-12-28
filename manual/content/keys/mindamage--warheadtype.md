---
key: MinDamage
scope: warheadtype
label: Warhead floor
see_also: [Verses, MaxDamage, Spread]
when_omitted:
  kind: inherited
  note: The MinDamage in the CombatDamage section of rules.ini.
---

A nonnegative `MinDamage` replaces the [global floor](/keys/mindamage/#scope-global-rules) for this warhead. The floor applies to unforced hits fewer than four distance steps from the impact, or at any distance if the warhead sets [`CellSpread`](/keys/cellspread/). A negative value uses the global floor.

Set `MinDamage=0` to let a hit deal zero damage when its [`Verses`](/keys/verses/) entry reduces the result to zero. [`MaxDamage`](/keys/maxdamage/) can cap the result below a positive floor. See [What the target loses](/systems/warheads/#what-the-target-loses).

```ini title="rules.ini"
[MyShellWH] ; a WarheadType registered in [Warheads]
MinDamage=5
```
