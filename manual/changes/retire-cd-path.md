---
title: The command line option -CD is replaced by -DATADIR, -USERDIR and SearchPaths
category: feature
release: 0.2.0
breaking: true
migration:
- Replace `-CD<path>` with [`-DATADIR=<path>`](/using/command-line/#data-directory) if the folder contains the data of the game.
- Use [`-USERDIR=<path>`](/using/command-line/#user-directory) for files with which a player replaces others. The settings and saved games are then also written to this folder.
- Add the path to [`SearchPaths`](/formats/opents-ini/#folders) under `[Paths]` in `opents.ini` if it is an additional folder of a mod.
targets:
- type: command
  id: launch:cd-path
  effect: removed
credit: [ZivDero]
---

`-CD<path>` no longer adds folders in which the game looks for files. The game ignores all options that start with `-CD`, like any other option that it doesn't know.
