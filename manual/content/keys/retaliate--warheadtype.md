---
key: Retaliate
scope: warheadtype
label: Warhead permission
see_also: ["BaseArmor", "Verses"]
when_omitted:
  kind: context-dependent
  note: "Each armor class uses the permission of its BaseArmor or, with no base, its own Retaliate, which is yes unless set."
---

`Retaliate` lists `yes` or `no` for each [armor class](/reference/enums/armor/), in the same order as [`Verses`](/keys/verses/). At `no`, an object does not [retaliate](/systems/target-selection/#retaliation) against an attacker of that class when the weapon it would use has this warhead. The setting also covers [a damaged structure](/systems/target-selection/#a-damaged-building).

```ini title="rules.ini"
[MyRifleWH] ; example WarheadType
Retaliate.heavy=no
PassiveAcquire.heavy=no
```

Set [`PassiveAcquire`](/keys/passiveacquire/) to `no` as well if the object should leave the attacker alone. Otherwise its next scan can pick the same attacker as an ordinary target.

A team turns on an attacker only when at least one member in formation, or an aircraft member, has a weapon that may hit the attacker and may retaliate against it. The attacker then becomes the target of the whole team, including members whose own warhead says `no`.

Damage from a [`Veinhole=yes`](/keys/veinhole/) warhead ignores this setting, as it ignores the [mission's](/keys/retaliate/#scope-mission-behavior).

`Retaliate.<armor>` sets one class by name, under the rules given for [`ForceFire.<armor>`](/keys/forcefire/#setting-one-class).
