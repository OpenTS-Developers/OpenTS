---
title: Cameos in the sidebar are now sorted, and mods can change their order
category: feature
release: 0.2.0
targets:
- type: system
  id: sidebar
  effect: changed
- type: key
  id: SidebarSorting
  effect: added
- type: key
  id: CameoSortOrder
  effect: added
- type: key
  id: SortCameoAsBaseDefense
  effect: added
- type: format
  id: save-games
  effect: changed
credit:
- ZivDero
- Rampastring
---

Before, new cameos were always added at the end of their column, so the order could be different in each game. Now they are [sorted](/systems/sidebar/#cameo-order) by type, such as infantry or vehicles, and then by their position in the lists of the rules. Walls, gates and base defenses come after the other buildings.

In `rules.ini`, [`CameoSortOrder`](/keys/cameosortorder/) moves the cameo of a unit, building or superweapon among the others of its type, even past walls, gates and base defenses. Lower numbers come first. [`SortCameoAsBaseDefense`](/keys/sortcameoasbasedefense/) sets whether a building is sorted with the base defenses.

Players who want the old order can set [`SidebarSorting=no`](/keys/sidebarsorting/) in `[Options]` of `sun.ini`.
