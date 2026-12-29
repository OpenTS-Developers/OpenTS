---
title: Allow multiplayer matches to load a saved game, even after they go out of sync
category: feature
release: 0.2.0
breaking: true
migration:
- Update tools that look for `SAVEGAME.NET`, so that they use the numbered files `SVGM_nnn.NET`.
targets:
- type: system
  id: out-of-sync-recovery
  effect: added
- type: format
  id: save-games
  effect: changed
- type: format
  id: spawn-ini
  effect: changed
- type: system
  id: network-packet-validation
  effect: changed
credit:
- ZivDero
- Rampastring
---

When a multiplayer match goes [out of sync](/systems/reconnect-dialog/#out-of-sync-games), it now stops, and a window opens. The host can load a saved game of this match, continue or quit. The others see a list of the players, can chat, and can quit after 10 seconds. With Continue, each computer now only removes the players whose games are different from its own. Before, there was only a box with two buttons, and its Continue button ended all connections.

The host can also [load a saved game of the match](/formats/save-games/#loading-during-a-match) in the options menu while it is running. The host is the human player with the lowest house number. After a saved game has been loaded this way, the host is the player with [`Host=yes`](/formats/spawn-ini/#the-host) in `[Settings]` of `spawn.ini`, if there is one.

All multiplayer matches now number their [saved games](/formats/save-games/#numbered-multiplayer-saves), starting with `SVGM_000.NET`. A new match deletes the numbered saves of the last one. If a match was started with `spawn.ini`, the game copies this file to `spawnSG.ini` when it saves for the first time. The game no longer writes `SAVEGAME.NET`.

ZivDero and Rampastring implemented the out-of-sync window and saved game loading in Vinifera on which these features are based.
