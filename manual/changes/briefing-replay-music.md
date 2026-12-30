---
title: Fix the music starting over after the briefing movie is played again
category: fix
release: 0.2.0
targets:
- type: system
  id: music
  effect: changed
credit: [ZivDero]
---

If the player watches the briefing movie again during a mission, the music now pauses and then continues where it stopped. Before, the track started from the beginning. The game also forgot whether the music was turned off or another track was about to start.
