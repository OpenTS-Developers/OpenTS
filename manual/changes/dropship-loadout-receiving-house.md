---
title: Fix dropship reinforcements crashing the game when they are for another house
category: fix
release: 0.3.0
targets:
- type: key
  id: StartingDropships
  effect: changed
- type: action
  id: TACTION_REINFORCEMENTS
  effect: changed
- type: action
  id: TACTION_REINFORCEMENTS_SPECIAL
  effect: changed
credit:
- ZivDero
---

If the player had filled dropships before the mission, and a trigger brought a team with only `DSHP` for another house, the game crashed. Now only the [loadout](/systems/mission-settings/#dropship-delivery) of the house that gets the team is used. If it is empty, the team doesn't arrive.

[`StartingDropships`](/keys/startingdropships/) now only works in missions. A skirmish or multiplayer map with this setting no longer shows the loadout screen, so its teams with only `DSHP` don't arrive.

If the rules had no aircraft `DSHP`, the actions [Reinforcement (team)...](/mapping/actions/taction-reinforcements/) and [Reinforcement (team) [at waypoint]...](/mapping/actions/taction-reinforcements-special/) stopped a Debug build with a failed assertion, and a Release build read invalid memory. Now they bring the team as usual.
