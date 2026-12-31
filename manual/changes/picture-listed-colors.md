---
title: Map pictures number the players' colors like SPAWN.INI
category: feature
release: 0.3.0
targets:
- type: format
  id: picture-ini
  effect: changed
breaking: true
migration:
- "In settings files with `Seats=Listed`, replace the numbers `0` to `7` in `Color` and `[HouseColors]` with `1`, `10`, `23`, `36`, `13`, `27`, `19` and `16`, in this order. With the colors of the original rules, the pictures then look as before."
credit: [ZivDero]
---

With `Seats=Listed` in a [map picture settings file](/formats/picture-ini/#players), `Color` and `[HouseColors]` were numbers from `0` to `7` for the eight colors in the menu. Now they are positions in the `[Colors]` list of `rules.ini`, as in [`spawn.ini`](/formats/spawn-ini/#players), so all colors can be used.
