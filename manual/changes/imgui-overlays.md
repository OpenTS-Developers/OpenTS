---
title: Add a window with frame rate and timings to Debug builds
category: internal
release: 0.2.0
targets:
  - type: command
    id: fixed:debug-benchmark-overlay
    effect: added
credit: [ZivDero]
---

In [developer mode](/systems/developer-mode/#turning-it-on), F6 opens a [benchmark window](/systems/developer-mode/#benchmark-window), both during a game and in the menus. It shows how many frames the game calculated and displayed in the last second, and how long each part of a frame takes. It also shows how long the rules and the map took to load.

The mouse only controls the window while the pointer is over it, and the keyboard only while one of its controls is in use. Otherwise, the game and its menus react as usual.
