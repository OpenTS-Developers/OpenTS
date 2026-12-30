---
title: Select Same Type no longer deselects other units, and works on the whole map when pressed twice
category: feature
release: 0.1.0
targets:
- type: command
  id: SelectType
  effect: changed
credit: [JoyfulShush, ZivDero]
---

[Select Same Type](/commands/selecttype/) now adds units to the selection. Before, it replaced the selection, so selected units outside the screen were lost. It also only looks for the types of the player's own units now. If an enemy or neutral unit was selected too, the hotkey used to select the player's units of this type as well.

Pressing it again within half a second selects the units of these types on the whole map instead of only on the screen.
