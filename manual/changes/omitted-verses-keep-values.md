---
title: Warheads keep their Verses when a map or later file changes other settings
category: fix
release: 0.3.0
targets:
- type: key
  id: Verses
  effect: changed
breaking: true
migration:
- Add `Verses=100%,100%,100%,100%,100%` to the section of a warhead in a map or later rules file if this section has no `Verses` and the warhead should do full damage to the five original armor types.
credit: [ZivDero]
---

If a map or a later rules file has the section of a warhead without [`Verses`](/keys/verses/), the values from the earlier file are now used. Before, the warhead did full damage to all armor types.
