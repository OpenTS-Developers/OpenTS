---
title: Triggers can be turned off for easy, medium or hard
category: fix
release: 0.1.0
breaking: true
migration:
- In the `[Triggers]` section of your maps, set the fields for easy, medium and hard to `1` for every difficulty level where the trigger should work. With `0`, it is now turned off there.
targets:
- type: action
  id: TACTION_ENABLE_TRIGGER
  effect: changed
credit: [ZivDero, tomsons26]
---

The three difficulty fields of a [trigger](/formats/scenario-triggers/#triggers) now work. Before, all triggers were active at every [difficulty level](/systems/trigger-springing/#difficulty), even with `0`. [Enable Trigger](/mapping/actions/taction-enable-trigger/) can't enable a trigger that is turned off this way.

In missions, this depends on the difficulty level that the player has chosen, and in skirmish and multiplayer on the difficulty of the AI from the menu.
