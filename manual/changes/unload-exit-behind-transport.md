---
title: Start the unload exit search directly behind the transport
category: fix
release: 0.3.0
targets:
- type: system
  id: transports
  effect: changed
credit:
- ZivDero
---

When a vehicle transport's rear points within about 1.4 degrees of halfway between two neighboring cells, its passengers now start their search for an exit cell from the same one of those two cells as Tiberian Sun. Since 0.1.0, a mistake in the reconstructed source made them start from the other one, so they could leave toward a different cell, and this fix corrects it. Builds on either side of this change can place passengers differently and desynchronize in a network game or replay.
