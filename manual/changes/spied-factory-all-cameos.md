---
title: Fix a missing cameo on spied Construction Yards
category: fix
release: 0.3.0
targets:
- type: system
  id: capture
  effect: changed
credit:
- ZivDero
---

When a [spied](/systems/capture/#spies) Construction Yard was producing a building and a base defense at the same time, a player who selected it only saw the cameo of the building. Now both are next to each other.
