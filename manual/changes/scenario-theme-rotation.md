---
title: Fix the music stopping after the track that a map sets with Theme
category: fix
release: 0.1.0
targets:
- type: key
  id: Theme
  effect: changed
credit: [ZivDero, AlexB, Rampastring]
---

When the track from [`Theme`](/keys/theme/) is over in a mission or match without an `Action` movie, the [playlist](/systems/music/#playlist) now goes on. Before, there was no more music.
