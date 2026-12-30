---
title: Allow mods to rename rules.ini and the other INI files that the game reads
category: feature
release: 0.2.0
targets:
- type: format
  id: opents-ini
  effect: changed
- type: format
  id: sound-ini
  effect: changed
- type: format
  id: theme-ini
  effect: changed
- type: format
  id: tutorial-ini
  effect: changed
- type: format
  id: ui-ini
  effect: changed
credit:
- ZivDero
---

In `[Files]` of [`opents.ini`](/formats/opents-ini/#the-files-it-reads), you can set other names for the files with the rules, artwork, AI, sounds, music, campaigns and translated rules, and for their Firestorm versions. The section also has settings for the file with the mission texts, for `ui.ini`, and for the file with the options of the player. `[Palettes]` sets the [two palettes](/formats/opents-ini/#palettes) that the game starts with. Without a setting, the file has the same name as in Tiberian Sun.

Firestorm is installed if the game finds the file set as `RulesExpansion`.

If one of the two palettes is missing, the game now starts without it. Before, it crashed.
