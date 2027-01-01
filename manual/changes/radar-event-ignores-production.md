---
title: Fix Goto Radar Event jumping to a factory after each finished unit
category: fix
release: 0.2.0
targets:
- type: command
  id: CenterOnRadarEvent
  effect: changed
credit: [ZivDero, dkeeton, Rampastring]
---

After a unit had left its factory, the [Goto Radar Event](/commands/centeronradarevent/) hotkey moved the view to this factory instead of the last attack or loss. In multiplayer, this even happened with the units and factories of other players. Finished units no longer have an effect on it.

dkeeton is credited for the ts-patches change that this follows, and Rampastring for the same change in Vinifera.
