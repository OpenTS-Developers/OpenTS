---
title: Load artwork and palettes from loose files and any archive
category: feature
release: 0.3.0
targets:
- type: format
  id: mix
  effect: changed
- type: format
  id: shp
  effect: changed
breaking: true
migration:
- Look for loose files and files in `EXPAND` archives that the game ignored before, such as an old copy of an `.SHP`. They are now used instead of the copy in a later archive.
credit:
- ZivDero
---

Files such as `.SHP`, palettes and `.FNT` fonts had to be in a [cached archive](/formats/mix/#caching), such as an `ECACHE` archive. Now they can also be loose files or in an `EXPAND` archive, and the normal [search order](/formats/mix/#search-order) applies to them.

Before, a copy in an `EXPAND` archive hid the one in a later archive, and the game treated the file as missing.
