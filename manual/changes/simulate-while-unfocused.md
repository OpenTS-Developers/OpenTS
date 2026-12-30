---
title: Allow missions and skirmish games to continue while another window is in front
category: feature
release: 0.2.0
targets:
- type: key
  id: SimulateWhileUnfocused
  effect: added
credit: [ZivDero, dkeeton]
---

With [`SimulateWhileUnfocused=yes`](/keys/simulatewhileunfocused/) in `[Options]` of `sun.ini`, missions and skirmish games don't pause while another program is in front. They have no sound during that time and don't react to the mouse and keyboard.

Without this setting, they still pause, but continue sooner when the player returns: the game checks for this every 10 milliseconds instead of every 500.
