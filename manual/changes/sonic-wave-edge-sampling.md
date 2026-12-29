---
title: Fix a possible crash when a sonic wave is scrolled off the screen
category: fix
release: 0.1.0
targets: []
credit: [ZivDero]
---

This could happen at the bottom and at the sides of the map view. Pixels at the edge that the wave would replace with something outside the map view are now only tinted.
