---
title: Allow clients to add observers, and show defeated players the whole map
category: feature
release: 0.2.0
targets:
- type: system
  id: observers
  effect: added
- type: format
  id: spawn-ini
  effect: changed
- type: format
  id: save-games
  effect: changed
- type: system
  id: map-visibility
  effect: changed
- type: system
  id: cloaking
  effect: changed
- type: system
  id: sidebar
  effect: changed
- type: system
  id: veterancy
  effect: changed
- type: system
  id: power
  effect: changed
- type: system
  id: ion-storms
  effect: changed
credit:
- ZivDero
- Iran
- dkeeton
---

A client can now add [observers](/systems/observers/), who only watch the match, in the `[IsSpectator]` section of [`spawn.ini`](/formats/spawn-ini/#observers). They count as defeated from the start and have no units or buildings, even if the map gives some to their country. They see the whole map and the radar, and the cloaked and underground units, pips and rank symbols of all players. In place of the credits, they see how long the match has lasted. They can only write to everyone or to the other observers, and aren't on the score screen or in the match statistics.

Defeated players now see as much as an observer, without shroud and fog.

With `CoachMode=yes` in the `[Settings]` section of `spawn.ini`, defeated players only see the ground that they have explored and what their allies show them, and can still write to these allies. See [Coach mode](/systems/observers/#coach-mode).

Iran wrote the observer support for the CnCNet spawner using Iran's own code for Red Alert. dkeeton added coach mode to ts-patches.
