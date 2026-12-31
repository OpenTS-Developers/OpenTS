---
title: Fix the music changing when a trigger plays a track that does not exist
category: fix
release: 0.3.0
targets:
- type: action
  id: TACTION_PLAY_MUSIC
  effect: changed
- type: mission
  id: TMISSION_PLAY_MUSIC
  effect: changed
credit:
- ZivDero
---

If [Play music theme...](/mapping/actions/taction-play-music/) or the team mission [Play music...](/mapping/missions/tmission-play-music/) had the number of a track that doesn't exist, the current track faded out and another one from the playlist started. Now the music doesn't change.
