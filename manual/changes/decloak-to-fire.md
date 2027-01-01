---
title: Allow units and buildings to fire without uncloaking
category: feature
release: 0.3.0
targets:
- type: key
  id: DecloakToFire
  effect: added
credit:
- ZivDero
---

With [`DecloakToFire=no`](/keys/decloaktofire/) on a weapon, units and buildings can fire it while they are cloaked or fading. They stay cloaked, and firing doesn't restart the `CloakDelay`.
