---
key: Type
scope: sounds
label: Sounds
summary: Sets how the sound gets quieter with distance, and if it is silent under the shroud.
section: sound-effects#distance
see_also: [Range, MinVolume, Control]
when_omitted:
  kind: value
  value: SCREEN
---

You can combine these words, with spaces between them:

| Word | What it does |
| --- | --- |
| `SCREEN` | The distance is counted from the edge of the player's view. |
| `LOCAL` | The distance is counted from the center of the view, so only sounds there have their full volume. |
| `GLOBAL` | The sound can be heard on the whole map, at [`MinVolume`](/keys/minvolume/) when it is far away. |
| `SHROUD` or `UNSHROUDED` | The sound is silent while its place is under the shroud. |
| `SHROUDED` | The sound can only be heard while its place is under the shroud. |

With `LOCAL`, [`Range`](/keys/range/#scope-sounds) has to be larger than half the width and half the height of the view, in cells, or the sound is already silent at the edges. A cell is 48 pixels wide and 24 pixels high, so a view of 1920 × 1080 pixels takes at least `24`.

`Type=GLOBAL SHROUD` with a `MinVolume` is for a loud explosion that shouldn't give away what happens under the shroud. Fog of war doesn't silence a sound.

Other words from Yuri's Revenge, such as `VIOLENT` or `PLAYER`, do nothing.
