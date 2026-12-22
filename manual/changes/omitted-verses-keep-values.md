---
title: Keep earlier Verses values when a file omits the key
category: fix
release: 0.3.0
targets:
- type: key
  id: Verses
  effect: changed
breaking: true
migration:
- In a map or later rules file that repeats a warhead's section without `Verses=` and needs full damage against every armor class, add `Verses=100%,100%,100%,100%,100%` to that section.
credit: [ZivDero]
---

A map or later rules file that changes only other keys of a warhead now keeps the `Verses=` percentages an earlier file gave it. Before, leaving `Verses=` out of the repeated section raised the warhead to full damage against every armor class.
