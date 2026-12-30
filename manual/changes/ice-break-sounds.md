---
title: Add settings for the sounds of breaking ice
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

Before, only cracking ice had a sound. When ice breaks, the game now also plays a random sound from the new list [`IceBreakSounds`](/keys/icebreaksounds/) in `[AudioVisual]`. If this list is empty, as in the original rules, a sound from [`IceCrackSounds`](/keys/icecracksounds/) is used.
