---
title: Fix the music staying silent when the file of a repeating track is missing
category: fix
release: 0.2.0
targets:
- type: key
  id: Repeat
  effect: changed
credit: [ZivDero]
---

If the file of a repeating track was missing, there was no music until the player chose another track. This happened with tracks that have [`Repeat=yes`](/keys/repeat/) in `theme.ini`, and with every track while ["Repeat"](/keys/isscorerepeat/) was on in the sound options. Now another track from the playlist is played during a game.
