---
key: Organic
summary: Limits infantry whose primary weapon uses the warhead to infantry targets when they look for a target.
see_also: ["Verses", "PassiveAcquire", "system:target-selection"]
when_omitted:
  kind: computed
  note: The warhead is organic when it deals exactly 0% to heavy armor.
---

Infantry whose primary weapon uses an `Organic=yes` warhead [considers only infantry](/systems/target-selection/#what-each-kind-of-object-considers) when it looks for a target. Computer-owned infantry with [`C4=yes`](/keys/c4/) or the `C4` [ability](/systems/veterancy/#abilities) also considers structures. `Organic=no` removes this limit, even when the warhead deals `0%` to `heavy` armor.

```ini title="rules.ini"
[MyRifleWH] ; example WarheadType
Verses=100%,60%,40%,0%,0%
Organic=no              ; still looks for light vehicles by itself
PassiveAcquire.heavy=no ; but not for heavy ones
```

The key does not change damage, and a player can still order an attack on any target the weapon may hit.

Without the key, the warhead's value for `heavy` decides, from whichever of [`Verses`](/keys/verses/), [`Modifier.heavy`](/keys/modifier/#modifierarmor-on-a-warhead), [`BaseArmor`](/keys/basearmor/) or the class's own default supplies it. A map that changes the value to or from `0%` therefore changes the result too. Once any file sets `Organic`, the value for `heavy` no longer matters.
