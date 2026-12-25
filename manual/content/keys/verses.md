---
key: Verses
summary: The percentage of a weapon's damage the warhead delivers against each armor class, in armor order.
see_also: ["Modifier", "BaseArmor", "Organic", "ForceFire", "PassiveAcquire", "Retaliate", "system:warheads", "system:ai-base-building", "system:target-selection"]
when_omitted:
  kind: value
  value: "100%,100%,100%,100%,100%"
  note: A later file that contains the warhead's section without the key keeps the entries an earlier file set.
---

`Verses` lists one percentage for each [armor class](/reference/enums/armor/): first `none`, `wood`, `light`, `heavy` and `concrete`, then the classes [`[ArmorTypes]`](/formats/rules-registries/#armor-types) adds, in the order they are registered. Damage from this warhead is multiplied by the entry for the target type's [`Armor`](/keys/armor/#scope-aircrafttype) class. A plain fraction such as `0.5` is accepted in place of `50%`, and entries after the last class are ignored. The warhead's [modifier for the kind of object](/systems/warheads/#modifiers-by-kind-of-object) then multiplies the result.

A shorter list sets only the classes it reaches. Each class after the list keeps the value an earlier file gave this warhead for it. A class that no file gave a value takes the value of its [`BaseArmor`](/keys/basearmor/), or its own [`Modifier`](/keys/modifier/), which is `100%` unless the class's section sets it.

[`Modifier.<armor>`](/keys/modifier/#modifierarmor-on-a-warhead) sets a single class by name.

```ini title="rules.ini"
[MyShellWH] ; example WarheadType
Verses=100%,80%,60%,40%,20% ; none, wood, light, heavy, concrete
```

A `0%` entry reduces damage to zero when the [`MinDamage`](/keys/mindamage/) in force is zero or lower. A positive floor still lets close targets take damage. See [What the target loses](/systems/warheads/#what-the-target-loses).

An empty `Verses=` counts as leaving the key out.

No value here forbids an attack. [`ForceFire`](/keys/forcefire/), [`PassiveAcquire`](/keys/passiveacquire/) and [`Retaliate`](/keys/retaliate/#scope-warheadtype) control which armor classes a weapon may fire at, pick and answer.

The same table also decides how objects armed with this warhead choose and answer targets:

- An object with two weapons prefers the one whose warhead has the higher entry against the target's class, as [Which weapon the score assumes](/systems/target-selection/#which-weapon-the-score-assumes) describes.
- The [threat score](/systems/target-selection/#the-threat-score) weighs how well each side's warhead does against the other's armor.
- An object whose chosen weapon has `0%` against its attacker's class does not [retaliate](/systems/target-selection/#retaliation).
- When the computer's base is attacked, it does not [call up](/systems/base-attacked/#which-objects-qualify) an object whose primary weapon has `0%` against the attacker's class.
- A `heavy` entry of exactly `0%` confines infantry whose primary weapon uses this warhead to [infantry targets](/systems/target-selection/#what-each-kind-of-object-considers), unless the warhead sets [`Organic=no`](/keys/organic/).
- A base defense armed with this warhead takes its anti-air and anti-armor [defense values](/systems/ai-base-building/#defense-values) from the `heavy` entry, and its anti-infantry value from the `none` entry.

In each of these except the infantry-target limit, the entry is first multiplied by the modifier for the kind of object.
