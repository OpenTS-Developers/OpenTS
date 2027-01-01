---
title: Fix out-of-sync matches caused by the shadows of aircraft
category: fix
release: 0.3.0
targets: []
credit:
- ZivDero
---

To draw the shadow of a voxel aircraft, the game briefly moved the aircraft to the ground. This only happened on computers that had the aircraft on the screen, so the players in a multiplayer match could end up with different games. The local player could also see a flying aircraft that should have been hidden. Now drawing the shadow has no effect on the game.
