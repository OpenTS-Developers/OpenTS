---
title: The base of a player who leaves a match started by a client is destroyed
category: feature
release: 0.2.0
targets:
- type: system
  id: leaving-a-match
  effect: added
- type: system
  id: reconnect-dialog
  effect: changed
- type: format
  id: spawn-ini
  effect: changed
breaking: true
migration:
- Set `AutoSurrender=no` under `[Settings]` in `spawn.ini` if the AI should take over the base of a player who leaves, instead of destroying it.
credit:
- ZivDero
- Rampastring
---

This applies when a player [leaves](/systems/leaving-a-match/#takeover-by-the-ai) a match that a client has started. With `AutoSurrender=no` in `[Settings]` of `spawn.ini`, the AI takes over the base instead, as it still does in matches from the game's own menu. The name of the player now stays in the diplomacy panel, the chat and the score screen after the AI has taken over.

Two other settings in the same section determine how long this computer waits before it removes another player. [`ConnTimeout`](/formats/spawn-ini/#timeouts) is for players who no longer make progress on the loading screen, and `ReconnectTimeout` for players who don't answer during the match. Both can be up to 36000 ticks of 16 milliseconds, which is 9.6 minutes, and every computer uses its own values.

Closing the window or pressing Alt+F4 during a match now works like Abort in the options menu. Before, it was ignored.

The game ignores `ContinueWithoutHumans` in `spawn.ini`. A match ends when no human player is left. A match with only observers goes on until one side is left.
