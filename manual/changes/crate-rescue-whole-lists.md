---
title: Fix unit crates freezing the game or not giving a harvester
category: fix
release: 0.2.0
targets:
- type: system
  id: crates
  effect: changed
credit: [ZivDero, AlexB]
---

A unit crate usually gives a [free harvester](/systems/crates/#money-and-vehicles) to a player who has a refinery but no harvester. Now all refineries in [`BuildRefinery`](/keys/buildrefinery/) and all harvesters in [`HarvesterUnit`](/keys/harvesterunit/) count for this. Before, only the first one in each list did. The player gets the first harvester in the list that the country they [act as](/keys/actslike/) can own, or the first in the list if there is none.

If there was no vehicle that the crate could give at random, for example because the player's country can't own any with [`CrateGoodie=yes`](/keys/crategoodie/), the game froze. Now the crate gives nothing.

AlexB is credited for the ts-patches bundle that was the first to use the whole lists.
