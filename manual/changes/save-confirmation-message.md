---
title: Add a message that shows whether the game was saved
category: feature
release: 0.2.0
targets:
- type: format
  id: save-games
  effect: changed
- type: command
  id: QuickSave
  effect: changed
credit:
- ZivDero
- Rampastring
---

When a player saves, the message `Game saved.` now appears, or `The game could not be saved.` if it fails. It replaces the box that confirmed a save before. In multiplayer, saving in the options menu didn't show anything. After a save in the menu, the message appears when the player returns to the map. If two players save on the same frame, there is only one saved game and one message.

During an automatic save, the message is `Auto-saving...`. It is now replaced with `Game auto-saved.` or, if it fails, with `The game could not be auto-saved.`
