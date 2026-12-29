---
title: The game always reads both sound.ini and sound01.ini, and both theme.ini and theme01.ini
category: feature
release: 0.2.0
targets:
- type: format
  id: sound-ini
  effect: changed
- type: format
  id: theme-ini
  effect: changed
breaking: true
migration:
- Remove settings from `sound01.ini` and `theme01.ini` that shouldn't override those in `sound.ini` and `theme.ini`, or remove these files if the game shouldn't load them. Both are now used even without Firestorm.
credit:
- ZivDero
---

The game now reads both files of each pair, even without Firestorm. If both have the same setting, the one in [`sound01.ini`](/formats/sound-ini/#the-two-files) or [`theme01.ini`](/formats/theme-ini/) is used. Before, `sound.ini` was ignored with Firestorm, and `theme01.ini` without it.

One file of each pair is now enough, so a mod can have only `sound01.ini` and `theme01.ini`. The game only refuses to start if both files of a pair are missing or can't be read.
