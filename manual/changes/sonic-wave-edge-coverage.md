---
title: Fix sonic waves ending before the edge of the screen
category: fix
release: 0.1.0
targets: []
credit: [ZivDero]
---

Sonic waves are now drawn up to the edge of the map view. Before, there was a strip without them. Pixels at the edge that would be replaced with something outside the map view only get the color of the wave.
