---
title: Cloaked units can now set off cell tags
category: feature
release: 0.3.0
targets:
- type: key
  id: CellTagsIgnoreStealth
  effect: added
- type: system
  id: trigger-springing
  effect: changed
- type: format
  id: save-games
  effect: changed
credit:
- JoyfulShush
---

With [`CellTagsIgnoreStealth=no`](/keys/celltagsignorestealth/) in `[General]` of `rules.ini`, fully cloaked infantry and vehicles set off [cell tags](/systems/trigger-springing/#cell-tags) when they enter the cell or its zone, or cross a line. With `yes`, they don't. The default is `yes`. Units that are still cloaking or uncloaking set them off with both.
