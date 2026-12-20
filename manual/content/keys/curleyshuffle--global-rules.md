---
key: CurleyShuffle
scope: global-rules
label: Global aircraft rule
when_omitted:
  kind: value
  value: "no"
---

```ini title="rules.ini"
[General]
CurleyShuffle=yes
```

While the target stays in range, `CurleyShuffle=no` lets a hovering aircraft fire successive [salvos](/keys/salvo/) from the same position. If it needs to turn to face the target, it turns in place.

With `CurleyShuffle=yes`, the aircraft picks a new firing position before starting another salvo. If it needs to turn to fire, it ends the current salvo early.

If the target moves out of range, either setting ends the salvo. The aircraft picks a new firing position if it has another round left.

Strafing aircraft ignore this setting. An aircraft strafes when its primary weapon fires a projectile with [`ROT`](/keys/rot/#scope-bullettype) of 1 or less and [`Inviso=no`](/keys/inviso/).
