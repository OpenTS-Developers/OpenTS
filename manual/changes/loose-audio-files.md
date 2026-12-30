---
title: Sound effects can be loose files, and also WAV, OGG, FLAC or MP3
category: fix
release: 0.2.0
targets:
- type: format
  id: aud
  effect: changed
credit: [ZivDero, CCHyper]
---

The [files of sound effects](/systems/sound-effects/#audio-files) can now be loose files in the game folder, or in any archive that the game loads. A loose file replaces one with the same name in an archive. Before, they only worked in an archive that is [cached](/formats/mix/#caching) at startup.

Besides `.AUD`, they can now be `.WAV`, `.OGG`, `.FLAC` or `.MP3` files. These are used instead of an `.AUD` file with the same name.

CCHyper is credited for the Vinifera version that this follows, which can play the same types of loose files.
