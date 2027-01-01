---
title: Fix Tiberium with Image=2 not growing, and crashes with Tiberium on slopes
category: fix
release: 0.2.0
targets:
- type: system
  id: tiberium
  effect: changed
- type: key
  id: Image
  scope: tiberium
  effect: changed
credit:
- ZivDero
- Rampastring
- dkeeton
---

Tiberium types with [`Image=2`](/keys/image/#scope-tiberium), the large crystals, had only one growth stage. Now they have twelve like all others, so they can grow and spread, and a harvester gets several units from each cell. The original `[Cruentus]` still doesn't grow or spread. To let harvesters collect the large crystals, also change the [`Land`](/keys/land/) of their overlays, which is `Rock` in the original rules.

There is no artwork of the large crystals for slopes, so they are now invisible there. This also applies to a type that gets `Image=2` from a later file. The game used to crash or show overlays of other types.

Tiberium that a map places on a corner slope, a steep slope or a double slope is now removed when the map is loaded. It used to show an overlay of another type and could crash the game. No original map has Tiberium there.

Rampastring and dkeeton are credited for the ts-patches fix that gave the large-crystal set twelve stages.
