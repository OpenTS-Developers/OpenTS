---
title: Fix players getting a different country than the one they chose in the menu
category: fix
release: 0.2.0
targets:
- type: key
  id: Side
  scope: multiplayer-settings
  effect: changed
credit: [ZivDero]
---

The menus for skirmish and LAN games only gave the player the right country if those with [`Multiplay=yes`](/keys/multiplay/) came first in `[Houses]`. Now their position doesn't matter.

If the country that the skirmish menu had saved as [`Side`](/keys/side/#scope-multiplayer-settings) in `sun.ini` came after the second one in `[Houses]`, the menu also switched to the second country in its list. This is fixed too.

The icon in the list of LAN players now depends on the side of the country. Countries of the first side have the icon and label of this side. All other countries have the icon of the second side. Countries of the second side have its label, and countries of later sides have their own names as labels. Before, only the first country in `[Houses]` had the icon and label of the first side.
