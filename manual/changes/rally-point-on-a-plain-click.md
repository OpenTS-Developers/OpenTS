---
title: Rally points are now set with a normal click
category: feature
release: 0.2.0
breaking: true
migration:
- 'Set `AltToRally=yes` in `[Options]` of `sun.ini` to keep the old controls.'
targets:
- type: key
  id: AltToRally
  effect: added
- type: key
  id: IsMobileWar
  effect: changed
- type: system
  id: production
  effect: changed
credit: [ZivDero, AlexB]
---

With a factory for vehicles, infantry or aircraft selected, a click on the ground now sets its rally point. With most factories, it used to have no effect. The force-move key, which used to set the rally point, no longer has an effect on a factory that can't undeploy.

Factories that can [undeploy](/keys/undeploysinto/), such as the mobile war factory from Firestorm, used to undeploy with a normal click. Now this sets their rally point too, and a click with the force-move key makes them undeploy.

Each player can go back to the old controls with [`AltToRally=yes`](/keys/alttorally/).

AlexB is credited for the ts-patches option this follows.
