---
title: Fix loud static in music and sounds when another sound starts
category: fix
release: 0.2.0
targets:
- type: format
  id: aud
  effect: changed
credit:
- ZivDero
---

When a sound effect started, the rest of the music or of another compressed sound sometimes turned into loud static. Now a new sound no longer affects those that are already playing.

If a [block](/formats/aud/#blocks) of a compressed file is larger than the limits, the sound now ends before this block, as it does with a wrong marker.
