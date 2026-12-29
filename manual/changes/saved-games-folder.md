---
title: Saved games are now in the folder Saved Games
category: feature
release: 0.2.0
targets:
- type: format
  id: save-games
  effect: changed
credit: [ZivDero, Rampastring]
---

The game now writes, lists and loads all [saved games](/formats/save-games/#files) in the folder `Saved Games`. It is in the game's own folder, or in the [user folder](/using/command-line/#user-directory) if there is one. The saved settings of random maps are there too.

Saved games from earlier versions are still in the game's own folder, but this version can't load them.

The missions after a loaded one now have the difficulty of the saved game. Before, they had the one that was set in the menu.

Rampastring wrote the patch of the same name for ts-patches.
