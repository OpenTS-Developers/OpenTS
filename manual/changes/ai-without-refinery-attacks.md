---
title: Fix the AI doing nothing when it runs out of money without a refinery to build
category: fix
release: 0.3.0
targets:
- type: system
  id: ai-base-building
  effect: changed
credit:
- ZivDero
- Rampastring
---

If the AI had lost its refineries and there was nothing left to build in its base plan, it deleted all refineries from the plan and kept waiting for money. Now its units attack.

Rampastring is credited for the Vinifera fix that this follows.
