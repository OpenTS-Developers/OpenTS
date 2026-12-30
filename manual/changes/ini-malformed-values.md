---
title: Fix random values when a number in an INI file can't be read
category: fix
release: 0.2.0
targets:
- type: format
  id: ini-syntax
  effect: changed
credit: [ZivDero]
---

This is about decimal numbers, points, offsets, vectors, colors and rectangles. If the value doesn't start with a number, or has fewer numbers than the setting needs, the game now uses the default, as if the setting were missing. The [debug log](/formats/ini-syntax/#debug-log) shows the file, section, setting and value.

Before, the missing numbers of most of these values were random. This could give a color random parts, or stop the game while it read the rules.
