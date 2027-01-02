---
title: EVA no longer says "Harvester under attack" when nobody attacks it
category: fix
release: 0.3.0
targets:
- type: key
  id: HarvesterUnderAttackThrottleTime
  effect: added
- type: system
  id: eva-speech
  effect: changed
credit:
- ZivDero
- Rampastring
---

Damage without an attacker, such as from a fire or an ion storm, no longer sets off the warning. With [`HarvesterUnderAttackThrottleTime`](/keys/harvesterunderattackthrottletime/), you can also set how often EVA can repeat it.

This is based on Rampastring's version for Vinifera.
