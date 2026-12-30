---
title: Allow service depots, hospitals and armories to have a rally point
category: feature
release: 0.3.0
targets:
- type: system
  id: production
  effect: changed
- type: key
  id: UnitRepair
  effect: changed
- type: key
  id: Hospital
  effect: changed
- type: key
  id: Armory
  effect: changed
credit:
- JoyfulShush
- Rampastring
---

Players can now set a [rally point](/systems/production/#rally-points) for a service depot, hospital or armory by selecting it and clicking on the ground. Units then go there when they are repaired, healed or promoted, instead of stopping next to the building. With [`AltToRally=yes`](/keys/alttorally/), players hold the force-move key for this, as with factories.

The rally point of a service depot can be anywhere. Aircraft always go there, and vehicles only if they can get to it. Otherwise, they stop next to the service depot.

As with factories, units with [`MoveToShroud=no`](/keys/movetoshroud/) ignore a rally point that is still under the shroud for their player.

Rampastring wrote the Vinifera feature that this is based on.
