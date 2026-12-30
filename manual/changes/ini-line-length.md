---
title: Fix the end of long lines in INI files being cut off
category: fix
release: 0.2.0
targets:
- type: format
  id: ini-syntax
  effect: changed
credit: [ZivDero, CCHyper, tomsons26]
---

Lines in INI files can now have any length. Before, everything after 511 characters was lost. Lists in `rules.ini`, such as `Prerequisite`, `Explosion`, `DebrisTypes`, `Owner` and the voices, were even cut after 128 characters. Now they are read completely.

Some other settings still have a maximum length. If a value is too long, the game uses as much of it as fits, and the debug log says so the first time, with the name of the setting. When the game itself writes an INI file, long lines stay complete.

Two other mistakes are fixed too:

- If the colors in [`ColorList`](/keys/colorlist/) of a particle had no parentheses, each red value lost its first digit and each blue value its last one.
- An incomplete line in [`[Tubes]`](/formats/scenario-terrain/#tunnels) of a map crashed the game. Now a missing position or direction is `0`, and the path of the tunnel ends at the last direction in the line.

CCHyper and tomsons26 wrote the Vinifera fix that allowed longer lists in `Owner`.
