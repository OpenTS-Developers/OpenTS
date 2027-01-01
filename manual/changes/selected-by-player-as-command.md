---
title: Fix Selected by player putting multiplayer matches out of sync
category: fix
release: 0.3.0
targets:
- type: event
  id: TEVENT_SELECTED
  effect: changed
credit:
- ZivDero
---

When a player selected a unit or building with a tag, the event [Selected by player](/mapping/events/tevent-selected/) only happened on this player's computer. If the trigger changed something in the game, the match went out of sync. Now the event happens on all computers, a moment after the selection.
