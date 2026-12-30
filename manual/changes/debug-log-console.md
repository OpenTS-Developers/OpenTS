---
title: The game writes a debug log each time it runs, and -XC shows it in a console
category: feature
release: 0.1.0
targets:
- type: command
  id: launch:console-debug
  effect: changed
credit: [ZivDero]
---

The logs are in the folder `Debug` next to `Game.exe` and are deleted after two weeks. Before, a Release build wrote no log, so there was nothing to read after a crash. A Debug build wrote `DEBUG.TXT`, which the next start replaced. The game no longer uses this file, but doesn't delete it either.

`-XC` now opens the console in a Release build too. Before, the game didn't start with it. A [log](/using/debug-logging/) can contain names and network addresses of players, so read it [before you share it](/using/debug-logging/#before-sharing-a-log).
