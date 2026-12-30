---
title: Fix AI players mixing up what they have scouted after a saved game is loaded
category: fix
release: 0.1.0
targets: []
credit: [ZivDero, tomsons26]
---

After loading, each AI player now uses its own scouting information again. Before, only the last entry was restored correctly, so an AI could use what another player had found.
