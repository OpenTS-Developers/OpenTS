---
key: CurleyShuffle
scope: aircrafttype
label: Aircraft-type override
when_omitted:
  kind: inherited
  note: The `CurleyShuffle=` value in `[General]` of `rules.ini`.
---

```ini title="rules.ini"
[ORCA]
CurleyShuffle=yes
```

`CurleyShuffle=` in an aircraft type's rules section overrides the global [`CurleyShuffle`](/keys/curleyshuffle/#scope-global-rules) setting for that aircraft. With `yes`, a hovering aircraft picks a new firing position before it starts another salvo; with `no`, it can fire successive salvos from the same position while the target stays in range.

If the target moves out of range, either value ends the salvo and the aircraft picks a new firing position if it has another round left. Strafing aircraft ignore this setting. An aircraft strafes when its primary weapon fires a projectile with [`ROT`](/keys/rot/#scope-bullettype) of 1 or less and [`Inviso=no`](/keys/inviso/).
