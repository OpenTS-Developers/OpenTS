---
title: Fix quoted paths, long options and more than 19 options on the command line
category: fix
release: 0.2.0
targets: []
credit: [ZivDero]
---

A path with spaces now works on the [command line](/using/command-line/#adding-options) if it is in quotes. Long options no longer crash the game at the start, and it no longer ignores those after the 19th.

A search path that is too long for Windows is now skipped. Before, it could overwrite memory.
