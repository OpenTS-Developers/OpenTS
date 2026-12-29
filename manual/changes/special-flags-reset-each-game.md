---
title: Fix bridge, Tiberium and harvester options carrying over to later games
category: fix
release: 0.3.0
targets:
- type: key
  id: BridgeDestruction
  effect: changed
- type: key
  id: DestroyableBridges
  effect: changed
- type: key
  id: HarvesterImmune
  effect: changed
- type: key
  id: TiberiumGrows
  scope: scenarios
  effect: changed
credit:
- ZivDero
---

Some options of a game were still active in the next ones, until the game was restarted. After one skirmish in which bridges couldn't be destroyed, for example, they couldn't be destroyed in any later skirmish. A skirmish after a multiplayer match had fast Tiberium growth and the harvester truce setting of this match. A mission without one of the settings in `[SpecialFlags]`, such as [`DestroyableBridges`](/keys/destroyablebridges/), used the value from the previous mission. Now each game starts with the defaults.
