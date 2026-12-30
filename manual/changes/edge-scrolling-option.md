---
title: Add an option to turn off scrolling at the edge of the screen
category: feature
release: 0.2.0
breaking: true
migration:
- Change `AutoScroll=no` in `[Options]` of `sun.ini` to `yes` if you want to keep scrolling at the edge of the screen.
targets:
- type: key
  id: AutoScroll
  effect: changed
credit:
- ZivDero
- dkeeton
---

[`AutoScroll=no`](/keys/autoscroll/) in `[Options]` of `sun.ini` now turns off scrolling at the edge of the screen. Before, the setting had no effect. In the menu, it is the option "Edge Scrolling". Players can still scroll with the keyboard, the right mouse button and the radar.

dkeeton is credited for this option in ts-patches, where it is called `DisableEdgeScrolling`.
