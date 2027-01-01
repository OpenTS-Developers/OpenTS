---
title: Fix maps smaller than the screen flickering and sliding around
category: fix
release: 0.2.0
targets: []
credit: [Belonit, ZivDero]
---

If the playable area of a map is narrower than the screen, it is now centered horizontally and doesn't scroll sideways. If it is shorter than the screen, it is centered vertically and doesn't scroll up and down. The rest of the screen is black.
