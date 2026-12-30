---
title: Fix the music ending after a track from outside the playlist
category: fix
release: 0.2.0
targets:
- type: system
  id: music
  effect: changed
credit: [ZivDero]
---

When a track from outside the [playlist](/systems/music/#playlist) ended during a game, there was no more music for the rest of the mission. Now the next track from the playlist follows. This also happens if the file of a track can't be played.
