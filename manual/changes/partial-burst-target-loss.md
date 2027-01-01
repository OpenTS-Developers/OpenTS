---
title: Fix bursts starting over when a unit loses its target for a moment
category: fix
release: 0.1.0
targets:
- type: key
  id: Burst
  effect: changed
credit: [ZivDero]
---

If a unit or building loses its target in the middle of a [`Burst`](/keys/burst/) and gets a new one before its full reload time is over, it now fires the remaining shots of the burst. Without a target until then, it starts with the first shot again.
