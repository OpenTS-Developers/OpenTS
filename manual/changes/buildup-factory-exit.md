---
title: Fix vehicles getting stuck in a war factory that is still in its buildup
category: fix
release: 0.3.0
targets:
- type: system
  id: production
  effect: changed
credit:
- ZivDero
---

Finished vehicles and infantry no longer come out of a factory that is still playing its buildup. They use another factory that can build them, or wait until the buildup ends. Before, a vehicle could appear inside a war factory during the buildup and then stay in there.
