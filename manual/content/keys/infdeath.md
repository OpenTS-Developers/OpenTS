---
key: InfDeath
summary: Determines how infantry dies when this warhead kills it.
section: destruction-and-debris#infantry-deaths
see_also: [Doggie, DeadBodies, InfantryExplode, FlamingInfantry, "system:walls-and-gates"]
when_omitted:
  kind: value
  value: "0"
---

| Value | What happens to the infantry |
| --- | --- |
| `0` | Disappears immediately |
| `1` | Plays `Die1` from its [`Sequence`](/keys/sequence/) and leaves a corpse from [`DeadBodies`](/keys/deadbodies/) |
| `2` | Plays `Die2` from its `Sequence` and leaves a corpse |
| `3` | Is replaced by the animation in [`InfantryExplode`](/keys/infantryexplode/) |
| `4` | Is replaced by the animation in [`FlamingInfantry`](/keys/flaminginfantry/) |
| `5` | Is replaced by the second animation in `[Animations]`, for electrocution |

Other values work like `0`. If you add or remove an entry at the start of `[Animations]`, another animation becomes the second one.

Some infantry dies differently:

- Infantry with [`Doggie=yes`](/keys/doggie/) plays `Die5` from its `Sequence` with `4` and `5`, and never leaves a corpse.
- Jumpjet infantry, infantry in falling [drop pods](/systems/drop-pods/), and cyborgs that are lying down or crawling, use `InfantryExplode` with every value.
- Infantry killed by a [laser fence](/systems/walls-and-gates/#units-in-a-fence) normally dies as if the warhead had `InfDeath=5`.

:::caution
Set `Die1` and `Die2` in the `Sequence` of all infantry, and `Die5` for infantry with `Doggie=yes`. If the infantry doesn't have the animation that the warhead needs, it survives the hit that should kill it, with 1 health.
:::
