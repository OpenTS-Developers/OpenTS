---
title: Fix tunnels on maps with more than 128 tunnel entries
category: fix
release: 0.3.0
targets:
- type: system
  id: movement-and-terrain
  effect: changed
credit:
- ZivDero
---

In [`[Tubes]`](/formats/scenario-terrain/#tunnels), all lines after the 128th caused problems. In tunnels defined on lines 129 through 256, units didn't follow the tunnel path and weren't treated as underground. From the 257th line on, they followed the path that was 256 lines earlier. Now all tunnels work.
