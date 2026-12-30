---
title: Sound effects come from the left or right and get quieter with distance
category: feature
release: 0.2.0
targets:
- type: format
  id: sound-ini
  effect: changed
- type: system
  id: sound-effects
  effect: added
credit: [ZivDero]
---

A [sound with a place on the map](/systems/sound-effects/#distance) is now heard on the left or right, depending on where this place is in the view. Outside the view, it gets quieter with the distance from the edge, and vertical distance counts double. It is silent at its [`Range`](/keys/range/#scope-sounds) in `sound.ini`, in cells.

[`Type`](/keys/type/#scope-sounds) changes this: with `GLOBAL`, the sound never gets quieter than its [`MinVolume`](/keys/minvolume/), and with `LOCAL`, the distance is measured from the center of the view.

When the player scrolls, sounds that are already playing change too. Before, they stayed as loud as they were at the start.

By default, up to 16 sound effects play at once. If there are [more](/systems/sound-effects/#too-many-sounds), a new sound plays only if it has a higher [`Priority`](/keys/priority/#scope-sounds) than the sound playing with the lowest `Priority`, or if it has the same `Priority` and is clearly louder. It then replaces that one.
