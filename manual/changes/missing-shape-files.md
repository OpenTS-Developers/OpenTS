---
title: Fix crashes when an SHP file is missing
category: fix
release: 0.3.0
targets:
- type: key
  id: Cameo
  effect: changed
- type: system
  id: sidebar
  effect: changed
- type: system
  id: veins
  effect: changed
- type: system
  id: campaign-progression
  effect: changed
credit:
- ZivDero
---

If an SHP file is missing, the picture is now invisible and the game goes on. These missing files crashed the game before:

- The SHP of a unit with `Turret=yes` that isn't a voxel.
- The SHP of a terrain object, when it was destroyed, or when the animation of a Tiberium tree ended. A terrain object without an SHP is now removed as soon as it starts to crumble.
- The SHP of a building, when it was under the fog of war.
- The animation in the `CellAnim` of a Tiberium overlay, when the radar showed the cell.
- The `VEINHOLE` file of the theater.
- The files of the [sidebar](/systems/sidebar/#sidebar-artwork) for the background, tabs, power bar and radar, or `SIDEBAR.PAL`. If `SIDE1.SHP`, `SIDE2.SHP` or `SIDE3.SHP` is missing, `SIDEGDI1.SHP` to `SIDEGDI3.SHP` are now used for all three.
- An animation of the map selection or the World Domination Tour, or a picture or font of the score screen.
- `SLOP01Z` to `SLOP04Z` of the theater. Without them, overlays on slopes are sorted as if the ground were flat.
- `C_SHADOW.SHP`. Without it, [cliffs cast no shadow](/systems/theaters/#cliff-shadows).

If the file of a cameo is missing after a saved game is loaded, `XXICON.SHP` is now shown, as in a new game. Before, the cameo was empty. If the player was an observer or had a spy in the factory, selecting this factory while it produced the unit crashed the game.

If artwork for the [dropship loadout](/systems/mission-settings/#dropship-loadout) is missing, the screen is skipped and the dropships stay empty.
