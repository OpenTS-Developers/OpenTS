---
title: Allow clients to let players build next to the buildings of allies
category: feature
release: 0.2.0
targets:
- type: system
  id: base-adjacency
  effect: changed
- type: format
  id: spawn-ini
  effect: changed
- type: key
  id: BuildOffAllyAnyStructure
  effect: added
breaking: false
credit:
- ZivDero
- Iran
- AlexB
- CCHyper
- tomsons26
---

With `BuildOffAlly=yes` in the `[Settings]` section of [`spawn.ini`](/formats/spawn-ini/#game-options), players can [build next to](/systems/base-adjacency/#building-next-to-allies) the buildings of their allies. Both players have to be allied with each other, and the building of the ally needs [`BaseNormal=yes`](/keys/basenormal/). Walls can't be continued from the walls or bibs of an ally. The setting has no effect on where the AI builds.

With [`BuildOffAllyAnyStructure=no`](/keys/buildoffallyanystructure/) in `[MultiplayerDefaults]` of `rules.ini`, players can only build next to the Construction Yards of their allies.

Iran is credited for the CnCNet spawner feature that this follows, AlexB for the ts-patches patch that corrected it, and CCHyper and tomsons26 for the Vinifera version.
