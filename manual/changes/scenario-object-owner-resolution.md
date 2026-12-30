---
title: Units, buildings and triggers of a map are skipped when their owner isn't in the game
category: fix
release: 0.1.0
targets:
- type: format
  id: scenario-objects
  effect: changed
credit: [ZivDero]
---

This happens if no human or AI player, `Neutral` or `Special` has the country that the map names as the [owner](/formats/scenario-objects/#owners). A tag whose trigger was skipped or doesn't exist has no effect.

The [follower](/formats/scenario-objects/#followers) of a vehicle is now always the vehicle on this line of `[Units]`. Before, a vehicle that was skipped or couldn't be placed made other vehicles follow the wrong one.
