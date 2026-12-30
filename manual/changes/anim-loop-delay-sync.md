---
title: Fix network games going out of sync because of animations with RandomLoopDelay
category: fix
release: 0.1.0
targets: []
credit: [ZivDero, tomsons26]
---

The random time from [`RandomLoopDelay`](/keys/randomloopdelay/) is now the same for all players. Before, each computer used a different one, and the match went out of sync the first time that an animation with this setting looped. Saved games contain this time too.
