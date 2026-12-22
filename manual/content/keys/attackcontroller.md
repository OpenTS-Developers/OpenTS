---
key: AttackController
summary: Whether an aircraft attacks from a hover or by strafing.
see_also: [Salvo, CurleyShuffle]
when_omitted:
  kind: value
  value: "Auto"
---

| Value | How the aircraft attacks |
| --- | --- |
| `Auto` | It strafes when its first weapon fires a projectile with [`ROT`](/keys/rot/#scope-bullettype) of 1 or less and [`Inviso=no`](/keys/inviso/). Otherwise it hovers, and [`CurleyShuffle`](/keys/curleyshuffle/) decides whether it changes position between salvos. |
| `Hover` | It stops within range of the target and fires successive [salvos](/keys/salvo/) from the same position. |
| `Shuffle` | It stops within range of the target and picks a new firing position before each salvo. |
| `Strafe` | It fires while flying over the target, then turns back for another pass. |

`Hover`, `Shuffle` and `Strafe` apply whatever projectile the weapon fires, and ignore `CurleyShuffle`.

```ini title="rules.ini"
[SCRIN]
AttackController=Shuffle
```

A Banshee strafes by default. With this setting, it hovers within range of its target, fires two shots, and moves to a new position before the next two. [`Salvo`](/keys/salvo/) changes the number of shots.

Check the first weapon before you choose `Hover` or `Shuffle`:

- Give its projectile a [`ROT`](/keys/rot/#scope-bullettype) of `1` or more, or [`Inviso=yes`](/keys/inviso/). A visible projectile with `ROT=0` is not aimed. From a stationary aircraft it flies much the same distance every time, so it passes over a close target and falls short of a distant one. The Orca Bomber's bomb is one of these: it hits a structure at its stock `Range=5` but misses at `4` or `9`.
- Give the weapon a [`Range`](/keys/range/#scope-weapontype) above `2`. With a shorter range, the aircraft finds no position to fire from and does not attack.

Lower [`Salvo`](/keys/salvo/) when you choose `Strafe` for a weapon with a long [`ROF`](/keys/rof/#scope-weapontype). The aircraft flies straight on until it has used every firing attempt of the pass, even with the target far behind it. With the default of five attempts, an Orca gets about 44 cells away before it returns; with `Salvo=2`, it gets about 16 cells away.

Values are matched without regard to case. An unrecognized value leaves the setting unchanged and is noted in the [debug log](/using/debug-logging/).
