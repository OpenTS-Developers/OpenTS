---
title: 'Fix network games going out of sync because of triggers with "Discovered by player"'
category: fix
release: 0.2.0
targets:
- type: system
  id: map-visibility
  effect: changed
- type: event
  id: TEVENT_DISCOVERED
  effect: changed
- type: event
  id: TEVENT_HOUSE_DISCOVERED
  effect: changed
credit: [ZivDero]
---

In a network game, the events [Discovered by player](/mapping/events/tevent-discovered/) and [House Discovered...](/mapping/events/tevent-house-discovered/) depended on the player at each computer. So a trigger could fire on one computer but not on another, and the game could go out of sync.

Now both events happen on all computers. "Discovered by player" happens when the first human player discovers the unit or building with the tag. Its owner doesn't count. "House Discovered..." happens when the first human player discovers a unit or building of another house.
