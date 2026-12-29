---
title: Fix a crash when a variable changes after Destroy Trigger
category: fix
release: 0.3.0
targets:
- type: system
  id: trigger-springing
  effect: changed
credit: [gibbo101]
---

The game crashed when a global or local variable changed while a tag had no trigger left, for example after [Destroy Trigger](/mapping/actions/taction-destroy-trigger/) had removed its only one. This affected the trigger actions Global Set, Global Clear, Local Set and Local Clear, and the script missions Set local and Clear local.
