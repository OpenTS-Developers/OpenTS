---
title: Endless sounds from Play Sound Effect At stay at their waypoint
category: feature
release: 0.2.0
targets:
- type: action
  id: TACTION_PLAY_SOUND_AT
  effect: changed
- type: format
  id: save-games
  effect: changed
credit: [ZivDero]
---

The action [Play Sound Effect At...](/mapping/actions/taction-play-sound-at/) can play a sound that [loops without end](/systems/sound-effects/#loops). It now gets quieter when the player scrolls away from the waypoint, and stops when it is out of range. When the player comes back, it starts again without its [attack](/systems/sound-effects/#attack-and-decay) samples. Before, its volume was set once, when the trigger fired.

Such a sound is now also stored in saved games and continues after loading. Sounds that don't loop are played once, as before.
