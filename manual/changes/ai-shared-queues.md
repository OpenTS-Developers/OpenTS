---
title: Add an option that limits the AI to building one thing at a time in each queue, like players
category: feature
release: 0.3.0
targets:
- type: key
  id: AISharedQueues
  effect: added
credit:
- ZivDero
---

Each factory of the AI builds independently, so with two war factories, the AI builds two vehicles at the same time. [`AISharedQueues`](/keys/aisharedqueues/) in `[General]` lists what the AI should build one at a time in its primary factory, as players do, such as `Vehicle` or `Infantry`. The list is empty by default, and the AI then builds as before.
