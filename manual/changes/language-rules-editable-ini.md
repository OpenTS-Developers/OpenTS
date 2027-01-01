---
title: Fix the game not starting with an edited langrule.ini
category: fix
release: 0.3.0
targets:
- type: format
  id: multiplayer-rules
  effect: changed
- type: format
  id: opents-ini
  effect: changed
credit:
- DerFlammenwerfer
- CCHyper
---

If the checksum in the `[Digest]` section of `langrule.ini` was wrong or missing, the game didn't start. Now it ignores this section, as in `langfs.ini`.

In multiplayer, only use the file for translated names. The game [doesn't compare it](/formats/multiplayer-rules/#same-files-for-everyone) with the one of the other players.

CCHyper is credited for doing the same in debug builds of Vinifera.
