---
title: Allow units and buildings to be immune to EMPs
category: feature
release: 0.2.0
targets:
- type: key
  id: ImmuneToEMP
  effect: added
- type: key
  id: IsCoreDefender
  scope: buildingtype
  effect: changed
- type: key
  id: IsCoreDefender
  scope: unittype
  effect: changed
- type: system
  id: emp-pulse
  effect: changed
- type: format
  id: save-games
  effect: changed
credit: [ZivDero, Rampastring]
---

With the new [`ImmuneToEMP=yes`](/keys/immunetoemp/), an EMP no longer [affects](/systems/emp-pulse/#affected-units) a unit or building: it isn't disabled, aircraft that are taking off or landing don't crash, and limpet mines aren't destroyed. The trigger event [Paralyzed](/mapping/events/tevent-paralyzed/) still happens.

Vehicles and buildings with `IsCoreDefender=yes` were always immune. Now this setting only makes `ImmuneToEMP=yes` the default for them, so you can turn the immunity off with `ImmuneToEMP=no`.

Rampastring wrote the Vinifera feature that this is based on.
