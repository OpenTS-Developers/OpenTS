---
title: Allow veteran and elite units and buildings to have their own sight
category: feature
release: 0.3.0
targets:
- type: system
  id: map-visibility
  effect: changed
- type: system
  id: veterancy
  effect: changed
- type: system
  id: target-selection
  effect: changed
- type: key
  id: VeteranSight
  scope: aircrafttype
  effect: added
- type: key
  id: EliteSight
  effect: added
credit:
- JoyfulShush
---

[`VeteranSight`](/keys/veteransight/#scope-aircrafttype) and [`EliteSight`](/keys/elitesight/) on a unit or building replace its `Sight` at these ranks. Without an `EliteSight`, elites use `VeteranSight` too. The new sight applies immediately after the promotion.

Aircraft now see as far as their rank and the ability `SIGHT` allow. Before, only their `Sight` was used. They still get no bonus for their height.

The player's units also use their rank's sight range to determine whether they can [return fire](/systems/target-selection/#returning-fire) against an attacker.
