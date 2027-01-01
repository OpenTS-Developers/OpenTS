---
title: The game no longer copies spawn.ini to spawnSG.ini
category: feature
release: 0.3.0
breaking: true
migration:
- "In a client that continues multiplayer matches with `spawnSG.ini`, keep a copy of `spawn.ini` when the match starts, and use that copy instead."
targets:
- type: format
  id: save-games
  effect: changed
- type: format
  id: spawn-ini
  effect: changed
credit:
- ZivDero
---

Before, the game copied `spawn.ini` to `spawnSG.ini` in the `Saved Games` folder when a multiplayer match was saved for the first time. It no longer does this, and a new match no longer deletes a `spawnSG.ini` from an older version. The CnCNet client doesn't need the file since version 3.0.1.
