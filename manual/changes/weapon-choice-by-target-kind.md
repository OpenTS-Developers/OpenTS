---
title: Never choose a weapon that cannot hit the target
category: fix
release: 0.3.0
targets:
- type: system
  id: target-selection
  effect: changed
- type: key
  id: Secondary
  effect: changed
- type: key
  id: SAM
  effect: changed
credit:
- ZivDero
---

An object with two weapons could choose one that cannot hit its target. A type with a ground cannon and anti-aircraft missiles, such as `4TNK`, fired the missiles when ordered to attack the ground, and while both weapons were reloading every object reported its first weapon, even against an aircraft only the second could hit. A weapon that cannot hit the target's kind is now never chosen while the other weapon can, and when both weapons are reloading the choice is made as though they were ready. A structure that fires both slots in one volley, as a `SAM=yes` defense or an upgraded one with two shooters does, skips a slot whose weapon cannot hit the target.

An object whose first weapon has a `Webby=yes` warhead and whose second slot is empty no longer crashes the game when something it cannot web attacks it.
