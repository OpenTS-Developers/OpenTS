---
key: CellAnim
scope: warheadtype
label: Blast animations
see_also: ["CellAnimChance", "OnFire", "AnimList", "system:warheads"]
when_omitted:
  kind: value
  value: none
  note: The blast picks from the OnFire list instead.
---

`CellAnim` lists the animations that [`CellAnimChance`](/keys/cellanimchance/) can start on the cells a blast affects. Each cell picks one entry at random, and every entry has the same odds.

```ini title="rules.ini"
[MyFlameWH] ; example WarheadType
CellAnimChance=40%
CellAnim=MYFIRE_SM,MYFIRE_MD ; example AnimTypes
```

An empty list, which `CellAnim=none` also gives, uses [`OnFire`](/keys/onfire/). If `OnFire` is empty too, no animation starts. To turn the animations off, leave `CellAnimChance` at `0%`.

An entry that names an animation missing from the [`[Animations]` list](/formats/rules-registries/) is added as a new animation, not rejected. A misspelled entry therefore gives no error and shows nothing.
