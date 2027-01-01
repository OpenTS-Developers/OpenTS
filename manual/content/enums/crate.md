---
enum_id: CrateType
slug: crate
title: Crate result
summary: What a crate can give, such as money, a vehicle or an explosion.
representation: token
bindings:
  key_value_types: [cratetype]
  scripting_parameter_types: []
source_files: [code/crate.hh, code/const.cpp, code/rules.cpp]
values:
  - { constant: CRATE_MONEY, value: 0, input: "Money", meaning: "Money." }
  - { constant: CRATE_UNIT, value: 1, input: "Unit", meaning: "A vehicle." }
  - { constant: CRATE_HEAL_BASE, value: 2, input: "HealBase", meaning: "Full health for all units and buildings of the player." }
  - { constant: CRATE_CLOAK, value: 3, input: "Cloak", meaning: "Units and buildings near the crate can cloak from now on." }
  - { constant: CRATE_EXPLOSION, value: 4, input: "Explosion", meaning: "Damages the unit that picks up the crate, and explodes 5 times near the crate." }
  - { constant: CRATE_NAPALM, value: 5, input: "Napalm", meaning: "Damages the unit that picks up the crate, and explodes once next to it." }
  - { constant: CRATE_SQUAD, value: 6, input: "Squad", meaning: "The same as `Money`." }
  - { constant: CRATE_DARKNESS, value: 7, input: "Darkness", meaning: "Covers the whole map with shroud again for the player. Has no effect for the AI." }
  - { constant: CRATE_REVEAL, value: 8, input: "Reveal", meaning: "Reveals the whole map for the player. Has no effect for the AI." }
  - { constant: CRATE_ARMOR, value: 9, input: "Armor", meaning: "Units and buildings near the crate take less damage." }
  - { constant: CRATE_SPEED, value: 10, input: "Speed", meaning: "Infantry and vehicles near the crate move faster." }
  - { constant: CRATE_FIREPOWER, value: 11, input: "Firepower", meaning: "Units and buildings near the crate do more damage." }
  - { constant: CRATE_ICBM, value: 12, input: "ICBM", meaning: "A missile superweapon that can be used once." }
  - { constant: CRATE_INVULN, value: 13, input: "Invulnerability", meaning: "Has no effect." }
  - { constant: CRATE_VETERAN, value: 14, input: "Veteran", meaning: "Promotes units and buildings near the crate." }
  - { constant: CRATE_ION_STORM, value: 15, input: "IonStorm", meaning: "Has no effect." }
  - { constant: CRATE_GAS, value: 16, input: "Gas", meaning: "Gas that does damage in the cell of the crate and the 8 cells around it." }
  - { constant: CRATE_TIBERIUM, value: 17, input: "Tiberium", meaning: "Tiberium on and around the crate." }
  - { constant: CRATE_POD, value: 18, input: "Pod", meaning: "Has no effect." }
---

You can't add new types. In missions, [`WoodCrate`](/keys/woodcrate/), [`SilverCrate`](/keys/silvercrate/) and [`WaterCrate`](/keys/watercrate/) set one of these types for each crate overlay. In skirmish and multiplayer, [`[Powerups]`](/formats/powerups/) sets how often each type appears.

Some types use a number from `[Powerups]`, such as the damage of an explosion. The table under [Contents](/systems/crates/#contents) explains it for each type.
