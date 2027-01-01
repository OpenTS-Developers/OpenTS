---
title: Add hotkeys to filter the selection by rank or health, or remove one unit
category: feature
release: 0.2.0
targets:
- type: command
  id: VeterancyFilter
  effect: added
- type: command
  id: VeterancyFilterAddLower
  effect: added
- type: command
  id: HealthFilter
  effect: added
- type: command
  id: HealthFilterAddLower
  effect: added
- type: command
  id: SelectOneLess
  effect: added
credit: [ZivDero, hacklex, dkeeton]
---

[Veterancy Filter](/commands/veterancyfilter/) keeps only the units with the highest rank in the selection. Each further press selects the next lower rank instead, and after the lowest one the highest again. [Health Filter](/commands/healthfilter/) does the same with red, yellow and green health, starting with red. [Veterancy Filter (Add Lower)](/commands/veterancyfilteraddlower/) and [Health Filter (Add Lower)](/commands/healthfilteraddlower/) then add the next level to the selection instead of replacing it. These hotkeys don't work while the player is placing a building.

[Select One Less](/commands/selectoneless/) removes one unit from the selection. Units whose primary weapon does no damage, such as harvesters and medics, are removed first, starting with the one that was selected last. The others follow in the order in which they were selected.

The five hotkeys have no default keys. Assign them on the [Keyboard screen](/formats/keyboard-ini/#keyboard-screen) or in the `[Hotkey]` section of `keyboard.ini`, as `VeterancyFilter`, `VeterancyFilterAddLower`, `HealthFilter`, `HealthFilterAddLower` and `SelectOneLess`.

hacklex is credited for the Vinifera filters that this follows, and dkeeton for the ts-patches hotkey that removes one unit.
