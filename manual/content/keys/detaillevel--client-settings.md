---
key: DetailLevel
scope: client-settings
label: Player settings
summary: How many effects the game shows, from 0 (low) to 2 (high).
section: game-options#detail-and-text
see_also: [TranslucencyDetailLevel, GameSpeed]
when_omitted:
  kind: value
  value: "2"
---

| Effect | `0` (Low) | `1` (Medium) | `2` (High) |
| --- | --- | --- | --- |
| Smoke and sparks | No | Yes | Yes |
| Lasers | Plain lines | Translucent | Translucent |
| Red glow of lasers | No | No | Yes |
| Translucent particles, such as smoke | No | No | Yes |
| Shock wave of the ion cannon | No | No | Yes |
| Flash of light from sparks | No | No | Yes |
| Shades of colored light on the ground | Few | More | Most |

Animations can have a [detail level](/systems/animations/#detail-level) too, and are invisible below it.
