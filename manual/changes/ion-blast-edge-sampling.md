---
title: Fix a possible crash when an ion cannon hits near the edge of the screen
category: fix
release: 0.1.0
targets: []
credit: [ZivDero]
---

This could happen at the highest [detail level](/keys/detaillevel/#scope-client-settings). Pixels at the edge that the shock wave would replace with something outside the map view now don't change.
