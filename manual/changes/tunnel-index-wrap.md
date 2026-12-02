---
title: Move objects through every tunnel on maps with many tunnels
category: fix
release: 0.3.0
targets:
- type: system
  id: movement-and-terrain
  effect: changed
credit:
- ZivDero
---

On a map whose `[Tubes]` section has more than 128 entries, an object entering a tunnel from a later entry went wrong. From the 129th to the 256th entry, it did not follow the tunnel's path and was not treated as underground. From the 257th entry on, it followed the path of the entry 256 places earlier. Objects now go through the tunnel they entered, whatever its position in the list.
