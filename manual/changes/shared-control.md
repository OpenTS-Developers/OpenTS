---
title: Allow players to let an ally command their units
category: feature
release: 0.2.0
targets:
- type: system
  id: shared-control
  effect: added
- type: command
  id: GrantControl
  effect: added
- type: format
  id: spawn-ini
  effect: changed
- type: system
  id: network-packet-validation
  effect: changed
credit:
- ZivDero
- dkeeton
---

With `SharedControl=yes` in `[Settings]` of [`spawn.ini`](/formats/spawn-ini/#game-options), players in a multiplayer match can give an ally control of their units. They select a unit or building of the ally and press the hotkey [Grant Control](/commands/grantcontrol/). The ally can then select the player's units and buildings and give them orders. Production, selling, repairs and power are still controlled only by the owner.

Pressing the hotkey again takes [control](/systems/chat/#shared-control) back. It also ends when the alliance ends, or when one of the two is defeated or leaves.

dkeeton wrote shared control for ts-patches.
