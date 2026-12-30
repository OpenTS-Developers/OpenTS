---
title: Fix a map that failed to load affecting all games after it
category: fix
release: 0.2.0
targets: []
credit: [ZivDero]
---

If a map couldn't be loaded, for example because it needed Firestorm and Firestorm wasn't installed, all later missions and matches until the game was closed ran with rules that are only meant for loading a map. Now a failed map no longer affects the next ones.
