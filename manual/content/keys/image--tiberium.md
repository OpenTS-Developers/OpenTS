---
key: Image
scope: tiberium
label: Tiberium types
summary: Which of the four sets of overlays this Tiberium uses.
section: tiberium#tiberium-types
when_omitted:
  kind: value
  value: "none"
  note: This setting is required.
---

| Value | Overlays |
| --- | --- |
| `1` | `TIB01` to `TIB20` |
| `2` | `BTIB01` to `BTIB12` |
| `3` | `TIB2_01` to `TIB2_20` |
| `4` | `TIB3_01` to `TIB3_20` |

:::danger
Set `Image` on every type in `[Tiberiums]`, or the game can crash as soon as there is Tiberium on the map. The same happens if a type in the list has no section.
:::

Give each type a different number. If two types have the same one, all Tiberium with these overlays belongs to the one that comes first in `[Tiberiums]`.

You can't use other overlays, but you can change the artwork of these. Except for `2`, it needs 12 frames for the growth stages, followed by 12 shadow frames.
