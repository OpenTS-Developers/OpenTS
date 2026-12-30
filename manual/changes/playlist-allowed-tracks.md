---
title: Fix music tracks playing although they aren't in the playlist
category: fix
release: 0.2.0
targets:
- type: key
  id: Normal
  effect: changed
- type: key
  id: IsScoreShuffle
  effect: changed
credit: [ZivDero]
---

If no other track was allowed in the [playlist](/systems/music/#playlist), the game chose the first one in `theme.ini`, even if it had [`Normal=no`](/keys/normal/), was for another side or had no file. Now it repeats the last track if that one is allowed, and otherwise plays no music.

With [shuffle](/keys/isscoreshuffle/), the next track is now a random one of those that are allowed.
