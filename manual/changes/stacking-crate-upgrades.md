---
title: Allow armor and firepower crates to stack
category: feature
release: 0.2.0
targets:
- type: key
  id: ArmorCrateStacks
  effect: added
- type: key
  id: FirepowerCrateStacks
  effect: added
- type: key
  id: ArmorCrateStacksAdditively
  effect: added
- type: key
  id: FirepowerCrateStacksAdditively
  effect: added
- type: system
  id: crates
  effect: changed
credit: [ZivDero, dkeeton]
---

With [`ArmorCrateStacks=yes`](/keys/armorcratestacks/) and [`FirepowerCrateStacks=yes`](/keys/firepowercratestacks/) in `[CrateRules]`, units and buildings get the bonus of these crates more than once.

Each crate normally multiplies the bonus by the last number of its entry in [`[Powerups]`](/formats/powerups/). With [`ArmorCrateStacksAdditively=yes`](/keys/armorcratestacksadditively/) and [`FirepowerCrateStacksAdditively=yes`](/keys/firepowercratestacksadditively/), this value is added instead, [even for the first crate](/systems/crates/#armor-speed-and-firepower).

dkeeton is credited for the patch in ts-patches that first let armor crates stack.
