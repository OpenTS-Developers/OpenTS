---
title: The Guard hotkey sends harvesters back to work and stops moving units
category: feature
release: 0.2.0
targets:
- type: command
  id: GuardObject
  effect: changed
credit: [ZivDero, AlexB, dkeeton, CCHyper]
---

The [Guard](/commands/guardobject/) hotkey now sends harvesters, including those for veins, back to harvesting, unless they are unloading. Before, unarmed harvesters ignored it, and armed ones guarded like any other armed unit.

All other units that can move and fire now guard the place where they are when the player presses the hotkey. Before, moving units went to their destination first and guarded there.

AlexB and CCHyper are credited for the harvesters in ts-patches and Vinifera, and dkeeton for the ts-patches change that lets units guard where they are.
