---
title: Fix the game closing when it loads certain damaged saves
category: fix
release: 0.3.0
targets:
- type: format
  id: save-games
  effect: changed
credit:
- ZivDero
---

When everything in a save could be loaded, but a unit or something else in it referred to something that wasn't there, the game showed `Save game load failed!` and closed. Now this is treated like any other [damaged save](/formats/save-games/#errors): the load menu and Quick Load show `Error loading game!`, a player in a multiplayer match leaves it, and a launch file that resumes the save is rejected.

After a save had only been loaded partly, saving in the options menu wrote this incomplete game to a file. Now it shows `Error saving mission!` after any failed attempt to load, and doesn't save until a game is loaded or started. Quick saves and autosaves already worked like this.
