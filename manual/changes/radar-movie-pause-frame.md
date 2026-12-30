---
title: Fix paused movies disappearing from the radar
category: fix
release: 0.3.0
targets:
  - type: action
    id: TACTION_PLAY_INGAME_MOVIE
    effect: changed
credit:
  - Belonit
  - ZivDero
---

When a [movie in the radar](/mapping/actions/taction-play-ingame-movie/) was paused, such as while the options menu was open in a mission, its picture disappeared until the movie went on. Now it remains visible.
