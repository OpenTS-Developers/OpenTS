---
key: OnFire
summary: The flames of a structure that a sparky warhead knocks down a damage level, and the default blast animations.
see_also: [Sparky, CellAnimChance, SmallFire, LargeFire, TreeFire]
when_omitted:
  kind: value
  value: ""
---

```ini title="rules.ini"
[AudioVisual]
OnFire=MYFIRE_SM,MYFIRE_MD,MYFIRE_LG ; AnimTypes registered in [Animations]
```

A structure that a [`Sparky=yes`](/keys/sparky/) warhead knocks down a damage level uses the first three entries, by position. The first two are the common flames and the third is the rare one; `Sparky` covers the roll that picks between them. It never uses entries after the third.

A blast with a [`CellAnimChance`](/keys/cellanimchance/) picks from this list when its warhead has no [`CellAnim`](/keys/cellanim/#scope-warheadtype) list. It can pick any entry, including those after the third, with equal odds.

[`SmallFire`](/keys/smallfire/) and [`LargeFire`](/keys/largefire/) supply the other structure fires, and [`TreeFire`](/keys/treefire/) supplies the flames on a burning terrain object.

:::danger[Give `OnFire` three entries]
The sparky roll takes each entry by position without checking the list length, and the list is empty until a rules file sets it. A roll that lands on a missing entry either crashes the game or creates an animation from unrelated memory. [`Sparky`](/keys/sparky/) gives the odds.
:::
