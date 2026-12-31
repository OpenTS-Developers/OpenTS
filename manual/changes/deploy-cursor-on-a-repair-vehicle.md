---
title: Fix deployable vehicles with a healing weapon not deploying on a click
category: fix
release: 0.2.0
targets:
- type: key
  id: DeploysInto
  effect: changed
credit: [ZivDero, Rampastring]
---

If a vehicle had both [`DeploysInto`](/keys/deploysinto/) and a [healing weapon](/systems/repair/#healing-weapons), a click on it while it was selected didn't deploy it, and the select cursor appeared. Now the deploy cursor appears, or the no-deploy cursor where it can't deploy, as with other vehicles. No original vehicle has both.
