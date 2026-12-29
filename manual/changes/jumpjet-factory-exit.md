---
title: Fix jumpjets blocking the barracks on their way to the rally point
category: fix
release: 0.1.0
targets:
- type: system
  id: production
  effect: changed
credit: [ZivDero, JoyfulShush]
---

New jumpjet infantry that has to fly to its [rally point](/systems/production/#rally-points) now goes straight there. Before, it first landed next to the building, and the next infantry unit couldn't come out during its flight.
