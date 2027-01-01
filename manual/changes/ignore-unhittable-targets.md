---
title: Fix units attacking targets that none of their weapons can hit
category: fix
release: 0.3.0
targets:
- type: system
  id: target-selection
  effect: changed
- type: system
  id: ai-team-execution
  effect: changed
- type: key
  id: AA
  effect: changed
- type: key
  id: AG
  effect: changed
credit:
- ZivDero
---

Armed units and buildings got the attack cursor over targets that none of their weapons can hit, and kept them as targets. For example, players could order a Titan to attack a flying aircraft. Now there is no attack cursor over such targets, even with the force-fire key. Units and buildings don't choose them, don't fire back at them, and abandon a target that they can no longer hit, such as an aircraft that takes off.

This also changes other situations:

- Buildings only get the attack cursor over a flying aircraft if one of their weapons has a projectile with [`AA=yes`](/keys/aa/).
- Medics and repair vehicles get no cursor for healing or repairing over a unit that their weapon can't hit.
- Aircraft on guard don't choose targets that they can't hit.
- If such a target blocks the way of infantry or vehicles, they go around it instead of stopping to attack it.
- An aircraft on the ground is always a target on land, or on water if it stands on water or a beach. Units with a weapon for that fire back at it.

Infantry that captures or blows up buildings, and hunter-seekers, can still choose targets that they don't fire at.

In a team, units that can't hit the target of the team now stay with the team and attack what they can hit. If an armed member can't hit the target and nobody else in the team can do anything against it, the team goes back to the target of its script. If it was already attacking that one, it goes on with the next line of the script.
