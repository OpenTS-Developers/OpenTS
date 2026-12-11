---
title: Keep a finished object that cannot leave its factory yet
category: fix
release: 0.3.0
targets:
- type: system
  id: production
  effect: changed
credit:
- ZivDero
---

A player's finished vehicle or infantryman that cannot leave its factory yet now stays finished and leaves as soon as it can, instead of the order being canceled and refunded. This happens while a war factory is still letting out the previous vehicle, while a barracks is still letting out the previous infantryman, and while objects stand on every cell beside the factory that the new one could leave onto.

A computer house's factory whose exit cells are all taken now also keeps the finished object and tries again later, instead of canceling and refunding it.
