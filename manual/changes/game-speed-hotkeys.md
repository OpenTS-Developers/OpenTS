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

Two new commands change the game speed during play. For a [`GameSpeed`](/keys/gamespeed/) from `0`, the fastest, to `6`, the slowest, Increase Game Speed steps toward `0` and Decrease Game Speed toward `6`, one step at a time; a value of `7` in `sun.ini`, which runs as fast as `0`, is set to `6` by either command. Neither command has a key binding until the player sets one, and both do nothing in a multiplayer game.
