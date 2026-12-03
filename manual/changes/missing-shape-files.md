---
title: Leave out artwork whose shape file is missing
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

A shape file that cannot be found no longer crashes the game when it is drawn or measured. Nothing is drawn in its place, and the game keeps running. These missing files used to crash the game:

- The image of a non-voxel unit with `Turret=yes`.
- A terrain object's image, when the object was destroyed or, for a Tiberium-spawning tree, when its animation ended. A terrain object without an image is now removed at its first animation step after it starts to crumble.
- A structure's image, when the structure was drawn under fog of war.
- The animation that a Tiberium overlay's `CellAnim=` names, when the radar colored the cell.
- The theater's `VEINHOLE` file.
- The side's sidebar backdrop, tab, power bar or radar files, or `SIDEBAR.PAL`. If any one of `SIDE1.SHP`, `SIDE2.SHP` and `SIDE3.SHP` is missing, all three are taken from `SIDEGDI1.SHP` to `SIDEGDI3.SHP`.
- A map selection or World Domination Tour animation, or a score screen picture or font.
- The theater's `SLOP01Z` to `SLOP04Z` files and `BUILDNGZ.SHP`. Without them, overlays on slopes and structures are drawn without depth sorting.
- `C_SHADOW.SHP`. Without it, cell shadows are not drawn.

A cameo file that cannot be found after a saved game is loaded now shows `XXICON.SHP`, as it does in a new game. Before, the cameo was blank, and a selected factory producing that object crashed the game when the player had infiltrated it with a spy or was observing.

If the dropship loadout screen's art is missing, the screen is skipped and no units are loaded into the dropships.
