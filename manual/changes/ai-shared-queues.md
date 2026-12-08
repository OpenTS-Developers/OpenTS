---
title: Let a computer house build one object at a time per production slot
category: feature
release: 0.3.0
targets:
- type: key
  id: AISharedQueues
  effect: added
credit:
- ZivDero
---

A computer house's factories each built separately, so two war factories built two vehicles at once. The new `AISharedQueues=` key under `[General]` in `rules.ini` lists the production slots, such as `Vehicle` or `Infantry`, in which a computer house builds one object at a time through its primary factory, as a player's house does. The key is empty by default, which keeps the old behavior.
