---
title: Sort art cut off at its left side by each pixel's own depth
category: fix
release: 0.3.0
targets: []
credit: [ZivDero]
---

When a structure, or tiberium or veins on a slope, was cut off at its left side while drawing, such as at the left edge of the view, and the cut fell inside a transparent area of its art, the rest of that row was depth sorted as if it sat further left. Each pixel now sorts by its own position.
