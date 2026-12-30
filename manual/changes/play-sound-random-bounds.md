---
title: Fix Play Sound Effect (Random) on maps with all waypoints or none
category: fix
release: 0.2.0
targets:
- type: action
  id: TACTION_PLAY_SOUND_RANDOM
  effect: changed
credit: [ZivDero, CCHyper]
---

On a map that uses all waypoints, the action [Play Sound Effect (Random)...](/mapping/actions/taction-play-sound-random/) could overwrite memory. Now it chooses from the first 100 waypoints that are on the map.

On a map without waypoints, it no longer plays a sound. Before, the sound came from cell `0,0` or from any other place.

CCHyper is credited for the Vinifera fix that this follows.
