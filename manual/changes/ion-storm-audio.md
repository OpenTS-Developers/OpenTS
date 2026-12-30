---
title: Music continues where it stopped after an ion storm, or plays on during it
category: feature
release: 0.2.0
targets:
- type: key
  id: IonStormVolume
  effect: added
- type: system
  id: ion-storms
  effect: changed
- type: system
  id: music
  effect: changed
credit: [ZivDero]
---

After an [ion storm](/systems/ion-storms/#sound-and-music), the music track from before the storm now continues where it was paused. Before, it started again from the beginning.

Mods can also add a sound with the name `IONSTORM` to `[SoundList]` in `sound.ini`. If its file exists, the storm then plays this sound instead of a track, and the music continues at the volume in [`IonStormVolume`](/keys/ionstormvolume/) in `theme.ini`.

When a game that was saved during an ion storm is loaded, the sound or track of the storm starts again.
