---
title: Fix the drawing order of buildings, Tiberium and veins at the left edge of the screen
category: fix
release: 0.3.0
targets: []
credit: [ZivDero]
---

When a building, or Tiberium or veins on a slope, was cut off on the left, such as at the edge of the view, and this went through a transparent area of its SHP, parts of it could be drawn in front of or behind the wrong things. Now the visible part is drawn as if nothing was cut off.
