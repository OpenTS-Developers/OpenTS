---
title: Stop a variable change crashing after a tag loses its triggers
category: fix
release: 0.3.0
targets:
- type: system
  id: trigger-springing
  effect: changed
credit: [gibbo101]
---

Changing a global or local variable no longer crashes the game when a tag has lost all its triggers, for example after Destroy Trigger removed its only trigger. The Global Set, Global Clear, Local Set, and Local Clear trigger actions and the Set local and Clear local team script missions all crashed in that state when they changed the variable's value. Elapsed time events tied to the variable on other tags still restart as before.
