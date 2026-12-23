---
title: Explosion edge and landed aircraft distance
category: fix
release: 0.3.0
targets:
- type: system
  id: warheads
  effect: changed
credit:
- Derflammenwerfer
---

A blast used to count every aircraft at half its true distance, so a landed aircraft took inflated splash damage, and it refused damage to a candidate at exactly one and a half cells. Only an aircraft in the air now counts at half distance; a landed aircraft counts at its true distance, like a vehicle. A candidate at exactly the blast's reach is damaged instead of refused.
