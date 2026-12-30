---
title: Fix gaps in repeated music, and repeating tracks that triggers can't replace
category: fix
release: 0.2.0
targets:
- type: key
  id: Repeat
  effect: changed
- type: key
  id: IsScoreRepeat
  effect: changed
- type: system
  id: music
  effect: changed
credit: [ZivDero]
---

A music track that repeats now starts again without a gap. When the player changes the option ["Repeat"](/keys/isscorerepeat/), this also applies to the current track.

If the game itself had started a track with [`Repeat=yes`](/keys/repeat/), such as the music of an ion storm or the main menu, the trigger action [Play music theme...](/mapping/actions/taction-play-music/) and the team mission [Play music...](/mapping/missions/tmission-play-music/) couldn't replace it. Now they can.
