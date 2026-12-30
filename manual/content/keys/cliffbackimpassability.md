---
key: CliffBackImpassability
summary: Turns low ground next to high cliffs into Rock.
section: terrain#ground-next-to-cliffs
see_also: [Land, NoUseTileLandType]
when_omitted:
  kind: value
  value: "0"
---

| Value | Effect |
| --- | --- |
| `0` | None |
| `1` | None |
| `2` | Ground next to a cliff that is at least 4 height levels higher has the [land type](/systems/terrain/#land-types) `Rock` |

With `2`, this happens behind the cliff and beside it, and also in some cells in front of it. `Clear`, `Water`, `Beach` and `Ice` become `Rock`. Other land types, such as roads and Tiberium, normally don't change, except below overlays with [`NoUseTileLandType=yes`](/keys/nousetilelandtype/).

Units and buildings can then only use this ground if the `[Rock]` section allows it.
