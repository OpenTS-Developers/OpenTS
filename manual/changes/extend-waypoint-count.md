---
title: Allow maps to have waypoints with numbers up to 32766
category: feature
release: 0.3.0
targets:
- type: system
  id: mission-settings
  effect: changed
- type: key
  id: Waypoint
  effect: changed
- type: key
  id: HomeCell
  effect: changed
- type: key
  id: AltHomeCell
  effect: changed
- type: format
  id: scenario-triggers
  effect: changed
- type: format
  id: save-games
  effect: changed
- type: action
  id: TACTION_PLAY_SOUND_RANDOM
  effect: changed
credit:
- JoyfulShush
- ZivDero
- CCHyper
---

The highest [waypoint](/systems/mission-settings/#waypoints) was `100`, or `CW` in letters. Now it is `32766`, or [`AVLG`](/formats/scenario-triggers/#waypoints).

Only the first two letters of a waypoint had a meaning, so `AAA` was the same as `AA`. Now it is waypoint `702`. Anything with a character that isn't a letter, such as `A1`, is no longer a waypoint. Before, it was the same as `A`.

If the map doesn't have the waypoint from [`AltHomeCell`](/keys/althomecell/), the view now starts in the middle of the map. Before, it normally started near the edge.

[Play Sound Effect (Random)...](/mapping/actions/taction-play-sound-random/) now chooses from all waypoints on the map. Before, it only chose from the first 100.

ZivDero and CCHyper wrote the original version for Vinifera.
