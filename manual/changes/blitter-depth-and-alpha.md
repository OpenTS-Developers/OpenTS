---
title: Fix translucent and remapped graphics with wrong overlaps or lighting
category: fix
release: 0.2.0
targets: []
credit: [ZivDero]
---

Some translucent graphics and some with remap colors were drawn in front of or behind other things incorrectly. Some remapped graphics also used the lighting of their first pixel for the pixels after it. Now each pixel has the right depth and lighting.
