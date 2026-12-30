---
title: Game speeds have new frame rates in missions and skirmish games
category: feature
release: 0.2.0
targets:
- type: key
  id: GameSpeed
  effect: changed
- type: key
  id: SimulateWhileUnfocused
  effect: changed
- type: system
  id: network-synchronization
  effect: changed
credit:
- ZivDero
- Rampastring
---

In missions and skirmish games, the [game speeds](/keys/gamespeed/) now have these frame rates:

| Game speed | Before | Now |
| --- | --- | --- |
| Fastest | No limit | No limit |
| Faster | 62.5 | 60 |
| Fast | 31.25 | 45 |
| Medium | 20.8 | 30 |
| Slow | 15.6 | 20 |
| Slower | 12.5 | 15 |
| Slowest | 10.4 | 10 |

Missions count their times in frames, so only their length in real time changes.

Multiplayer games run at their exact frame rate too. Before, a game with 60 frames per second ran at 62.5.

A multiplayer game no longer slows down while another window is in front or the game is minimized, and doesn't keep a processor core busy. Before, a game with 45 frames per second dropped to about 31. The same applies to missions and skirmish games with [`SimulateWhileUnfocused=yes`](/keys/simulatewhileunfocused/).

Rampastring is credited for the change in ts-patches that the speeds of missions and skirmish games come from.
