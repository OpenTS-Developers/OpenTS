---
title: New sides can have their own sidebar, menus and EVA
category: fix
release: 0.2.0
targets:
- type: key
  id: Player
  scope: scenarios-2
  effect: changed
- type: key
  id: SpeechSide
  effect: changed
credit: [ZivDero]
---

The artwork, the interface and the voices now depend on the [side](/systems/countries/#new-sides) of the player's country. In a mission, this is the country in [`Player`](/keys/player/), and in skirmish and multiplayer the one that the player has chosen. Before, only GDI and Nod were possible, and countries of a third side looked and sounded like Nod. In campaign missions, [`SpeechSide`](/keys/speechside/) could already set the voices of a third side, but nothing else.

Saved games now contain the player's country and side, so they look the same after loading.

If a side's `SIDEC<nn>.MIX` is missing, the game uses the [archives of the first side](/formats/mix/#side-archives). Before, the map or saved game didn't load.
