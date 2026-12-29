---
title: Allow skirmish and multiplayer maps to set alliances for starting positions
category: feature
release: 0.2.0
targets:
- type: key
  id: Allies
  effect: changed
- type: format
  id: scenario-objects
  effect: changed
credit:
- ZivDero
---

Skirmish and multiplayer maps can now have [`Allies`](/keys/allies/#skirmish-and-multiplayer) in `[Spawn1]` to `[Spawn8]`, with a list of starting positions or countries. The player who starts at the position in the name of the section is then allied with the players at these positions and with all players of these countries, in addition to the alliances from the lobby or client.

The alliances only work in one direction, so enter both. If nobody starts at a position, its section is ignored.
