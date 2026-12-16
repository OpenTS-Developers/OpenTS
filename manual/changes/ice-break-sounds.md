---
title: Play a sound when ice breaks
category: feature
release: 0.3.0
targets:
- type: key
  id: IceBreakSounds
  effect: added
- type: key
  id: IceCrackSounds
  effect: changed
credit: [ZivDero]
---

Ice broke in silence; only cracking played a sound. Each break now plays one sound from the new `IceBreakSounds=` list under `[AudioVisual]`, placed at the broken cell. While that list is empty the game picks from `IceCrackSounds=`, so breaks in the stock game play a cracking sound.
