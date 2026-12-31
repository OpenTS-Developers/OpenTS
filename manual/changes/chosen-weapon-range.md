---
title: Fix buildings ignoring targets that only their secondary weapon has in range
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

A building could ignore a target in range of its secondary weapon because the primary weapon didn't have enough range. Buildings and the attack cursor now use the range of the [weapon that is chosen](/systems/weapons/#secondary-weapon) for the target.
