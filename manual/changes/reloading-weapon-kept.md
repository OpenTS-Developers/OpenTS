---
title: Fix units switching to a weapon that is blocked
category: fix
release: 0.3.0
targets:
- type: system
  id: weapons
  effect: changed
- type: key
  id: IonSensitive
  effect: changed
credit:
- ZivDero
---

While a unit reloaded, it could choose a weapon that can't be fired at the moment, for example one with [`IonSensitive=yes`](/keys/ionsensitive/) during an ion storm. Now it keeps the weapon that it is reloading.
