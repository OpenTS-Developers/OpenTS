---
title: Check range with the weapon chosen for the target
category: fix
release: 0.3.0
targets:
- type: system
  id: target-selection
  effect: changed
- type: key
  id: Primary
  effect: changed
- type: key
  id: Secondary
  effect: changed
- type: system
  id: cloaking
  effect: changed
- type: system
  id: ai-team-execution
  effect: changed
- type: key
  id: UseFireParticles
  effect: changed
- type: key
  id: Annoyance
  effect: changed
- type: key
  id: Artillary
  effect: changed
- type: key
  id: IsJuggernaut
  effect: changed
- type: key
  id: TickTank
  effect: changed
credit:
- ZivDero
---

A structure could reject a target its second weapon could reach because its first weapon fell short. Structures and the attack cursor now check the range of the weapon chosen for the target.
