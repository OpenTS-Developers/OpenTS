---
title: Fix a possible crash when a laser or disruptor beam is drawn at the edge of the screen
category: fix
release: 0.1.0
targets: []
credit: [ZivDero]
---

This could happen at the highest [detail level](/keys/detaillevel/#scope-client-settings). In some cases, the beam also ended two pixels before the edge. Now it is drawn up to the edge.
