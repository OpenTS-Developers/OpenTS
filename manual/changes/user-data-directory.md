---
title: Allow each player to have their own folder for settings, hotkeys and saved games
category: feature
release: 0.2.0
targets:
- type: command
  id: launch:user-directory
  effect: added
credit: [ZivDero]
---

With the new command line option [`-USERDIR=<path>`](/using/command-line/#user-directory), the game writes the files of the player to this folder, and creates it if it doesn't exist. These are the settings, hotkeys, saved games, the hall of fame, recordings, saved random maps, screenshots, and files that are downloaded for a multiplayer match. Saved games are in its folder `Saved Games`, and screenshots in `Screenshots`. Without the option, the game stores all these files in the game folder, using the same two subfolders for saved games and screenshots.

A file in this folder is used before all others with the same name. So a mod can include default settings or hotkeys, which are used until the player has their own. If the player's file is deleted, for example by resetting the hotkeys, the one from the mod is used again.
