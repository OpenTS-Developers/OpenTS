---
title: Allow the files of the original game to be in another folder
category: feature
release: 0.2.0
targets:
- type: command
  id: launch:data-directory
  effect: added
credit: [ZivDero]
---

With the new command line option [`-DATADIR=<path>`](/using/command-line/#data-directory), the game reads its data from the specified folder in addition to the program folder. It also reads [`opents.ini`](/formats/opents-ini/) from there. If the folder doesn't exist, the game shows an error and doesn't start.

The game never writes to this folder. So several players can share one copy of the data, even in a write-protected folder, and use [`-USERDIR`](/using/command-line/#user-directory) for their own settings and saved games.
