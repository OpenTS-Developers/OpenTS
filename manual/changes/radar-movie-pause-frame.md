---
title: Keep a paused radar movie visible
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

A full redraw of the radar pane no longer erases the movie playing in it. A paused movie stays visible, such as while the options menu is open in a campaign, where its picture used to disappear until the movie resumed.
