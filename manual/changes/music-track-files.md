---
title: Allow music in WAV, OGG, FLAC and MP3 files, and a volume for each track
category: feature
release: 0.2.0
targets:
- type: key
  id: Sound
  effect: added
- type: key
  id: Volume
  effect: added
  scope: themes
- type: format
  id: theme-ini
  effect: changed
credit: [ZivDero, CCHyper]
---

Besides `.AUD` files, the game now plays music from `.WAV`, `.OGG`, `.FLAC` and `.MP3` files. It looks for them in the same places and in the same order as for [sound effects](/systems/sound-effects/#audio-files).

In `theme.ini`, [`Sound`](/keys/sound/) specifies the file if its name differs from the track's ID, and [`Volume`](/keys/volume/#scope-themes) sets how loud the track is.

CCHyper is credited for the music files in Vinifera, which use the same settings and which this is based on.
