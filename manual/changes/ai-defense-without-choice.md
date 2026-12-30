---
title: Fix a crash when the AI finds no base defense to build
category: fix
release: 0.2.0
targets:
- type: system
  id: ai-base-building
  effect: changed
credit: [ZivDero, Rampastring]
---

The game could crash when the AI chose a [base defense](/systems/ai-base-building/#base-defenses) at random from several possible ones and ended up with none. Now it skips this base defense, as it does when none is available.

Rampastring is credited for the fix in Vinifera, which this one is based on.
