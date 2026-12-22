---
key: BaseArmor
summary: The armor class whose values this class takes from a warhead that gives it none.
see_also: ["Modifier", "Verses", "ForceFire", "PassiveAcquire", "Retaliate"]
when_omitted:
  kind: context-dependent
  note: The class has no base and uses its own Modifier.
---

`BaseArmor` names the [armor class](/reference/enums/armor/) this class copies damage values and targeting permissions from. When a warhead gives this class no value, the class takes that warhead's value for the base:

```ini title="rules.ini"
[ArmorTypes]
0=plate

[plate]
BaseArmor=heavy

[MyShellWH] ; example WarheadType
Verses=100%,80%,60%,40%,20% ; plate takes 40%, the heavy entry
```

A base can have a base of its own. The class takes the value of the nearest class in the chain that the warhead gives one, or the [`Modifier`](/keys/modifier/) of the last class in the chain when the warhead gives none of them a value.

[`ForceFire`](/keys/forcefire/), [`PassiveAcquire`](/keys/passiveacquire/) and [`Retaliate`](/keys/retaliate/#scope-warheadtype) follow the same chain, each on its own.

Nothing else is copied. A class based on `wood` does not burn as a `wood` terrain object does, and a [`Wood=yes`](/keys/wood/) warhead does not treat a wall of that class as wooden.

`BaseArmor=none` copies the values of the class `none`. No value removes a base that an earlier file set.

Two values are ignored and noted in the debug log, and the class keeps the base it had:

- a name that is not an armor class;
- this class itself, or a class whose own chain of bases already includes this class.
