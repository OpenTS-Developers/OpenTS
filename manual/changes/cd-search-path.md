---
title: The game no longer needs a CD, and -CD adds a folder for game files
category: feature
release: 0.1.0
breaking: true
targets:
- type: command
  id: launch:cd-path
  effect: changed
- type: key
  id: PlayIntro
  effect: added
- type: key
  id: CD
  effect: removed
  scope: map-packets
- type: key
  id: CD
  effect: removed
  scope: multiplayer-maps
- type: key
  id: CD
  effect: changed
  scope: campaign
credit: [ZivDero]
---

`-CD<path>` now adds a folder where the game looks for its files, in Debug and Release builds. It no longer selects a CD drive or changes which map and movie archives are loaded. Check shortcuts that use it.

[`PlayIntro`](/keys/playintro/) in the `[Intro]` section of `sun.ini` replaces the settings for the intro of each CD. With `yes`, the game plays `EVA.VQA` at the start and then sets it to `no`.

The [`CD`](/keys/cd/) of a campaign now only determines the movie before its first mission and the picture on the loading screen. `CD` in map packs and multiplayer maps is ignored.
