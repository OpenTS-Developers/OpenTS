---
title: Add -MULTIINSTANCE to run several copies of the game at the same time
category: feature
release: 0.2.0
targets:
- type: command
  id: launch:multiple-instances
  effect: added
credit: [ZivDero, dkeeton]
---

With the new command line option [`-MULTIINSTANCE`](/using/command-line/#multiple-instances), the game starts even if another copy is already running, for example to test a network match on one computer. This copy also doesn't prevent others from starting later.

Without the option, the game still closes if another copy without it is running, and brings the window of a running copy to the front.

dkeeton wrote the ts-patches change for debugging that this is based on.
