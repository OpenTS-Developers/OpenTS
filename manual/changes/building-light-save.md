---
title: Keep a building's light attached across a load
category: fix
release: 0.3.0
targets: []
credit:
- ZivDero
---

After a save was loaded, the glow of a building that lights the ground around it stayed on the map when the building was sold, destroyed, undeployed or powered down, and some buildings that had not yet opened gained a second glow when they did. A loaded building now keeps its light, so its glow behaves as it does in a game that was never saved.
