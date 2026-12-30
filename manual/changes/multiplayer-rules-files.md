---
title: Add MPLAYER.INI for rules that only apply in skirmish and multiplayer
category: feature
release: 0.2.0
targets:
- type: format
  id: multiplayer-rules
  effect: added
- type: format
  id: opents-ini
  effect: changed
- type: format
  id: rules-registries
  effect: changed
credit:
- ZivDero
---

Skirmish and multiplayer now also read [`mplayer.ini`](/formats/multiplayer-rules/), and with Firestorm `mplayerfs.ini` too. Both files are optional and are written like `rules.ini`, but [a few settings](/formats/multiplayer-rules/#what-they-cannot-do) don't work there. They are read after all other rules files and before the map, so a map can still replace their settings.

You can give the files other names in [`opents.ini`](/formats/opents-ini/#the-files-it-reads), with `MultiplayerRules` and `MultiplayerRulesExpansion` under `[Files]`.

All players need the same copies, because both files are part of the checksum of the rules that the host compares when somebody joins. Without these files, the checksum is the same as before.
