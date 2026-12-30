---
title: AI players can get any country that is in the menu, not only the first two
category: fix
release: 0.2.0
targets:
- type: key
  id: Multiplay
  effect: changed
credit: [ZivDero]
---

If the launch file doesn't set the country of an AI player, the game now chooses a random one with [`Multiplay=yes`](/keys/multiplay/) in `rules.ini`. If there is none, it uses the first country in `[Houses]`. Before, the AI got one of the first two countries in `[Houses]`, even if players couldn't choose them.

With the original rules, this changes nothing, because only the first two countries have `Multiplay=yes` there.
