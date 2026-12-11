---
title: Add hotkeys to change game speed
category: feature
release: 0.3.0
targets:
- type: command
  id: IncreaseGameSpeed
  effect: added
- type: command
  id: DecreaseGameSpeed
  effect: added
credit:
- JoyfulShush
---

Two new commands change the game speed during play. For a [`GameSpeed`](/keys/gamespeed/) from `0`, the fastest, to `6`, the slowest, Increase Game Speed steps toward `0` and Decrease Game Speed toward `6`, one step at a time; in a campaign mission or skirmish the change also replaces the player's `GameSpeed` setting, as a pick in the game controls dialog does. Neither command has a key binding until the player sets one, and both do nothing in a multiplayer game.
