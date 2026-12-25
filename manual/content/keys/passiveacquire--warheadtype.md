---
key: PassiveAcquire
scope: warheadtype
label: Warhead permission
see_also: ["BaseArmor", "Verses"]
when_omitted:
  kind: context-dependent
  note: "Each armor class uses the permission of its BaseArmor or, with no base, its own PassiveAcquire, which is yes unless set."
---

`PassiveAcquire` lists `yes` or `no` for each [armor class](/reference/enums/armor/), in the same order as [`Verses`](/keys/verses/). At `no`, an object does not pick a target of that class by itself when the weapon it would use has this warhead. This covers every [scan](/systems/target-selection/#when-an-object-scans), including Guard, Hunt and a team looking for its next target.

```ini title="rules.ini"
[MyRifleWH] ; example WarheadType
PassiveAcquire=yes,yes,yes,no ; none, wood, light, heavy
```

The object still attacks such a target when:

- a player, a trigger or its team gives it the target;
- the target damages it and it [retaliates](/keys/retaliate/#scope-warheadtype);
- a computer house [calls it back](/systems/base-attacked/#which-objects-qualify) to defend the base.

Only the [weapon chosen against the target](/systems/target-selection/#which-weapon-the-score-assumes) counts. That choice depends on range and reloading, so an object whose two weapons disagree can skip a target at one moment and pick it at another. Give both warheads the same value to prevent this.

Infantry that would capture or sabotage a structure, and hunter seekers, ignore the setting for targets they [use without firing](/systems/target-selection/#when-no-weapon-may-hit-a-target).

`PassiveAcquire.<armor>` sets one class by name, under the rules given for [`ForceFire.<armor>`](/keys/forcefire/#setting-one-class).
