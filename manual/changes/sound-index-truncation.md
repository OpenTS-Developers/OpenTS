---
title: Fix silent StartSound and ExpireSound when there are more than 255 sounds
category: fix
release: 0.1.0
targets: []
credit: [ZivDero, tomsons26]
---

`ExpireSound` of animations and `StartSound` of voxel debris can now use every sound in the list. Before, entry 255 of the list, counted from `0`, and every 256th after it were silent. For `BounceSound`, they still are. The list of the original game is already longer than that.
