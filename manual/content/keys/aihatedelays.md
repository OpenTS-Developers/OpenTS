---
key: AIHateDelays
summary: How long the AI waits before it chooses an enemy that hasn't attacked it, in skirmish and multiplayer, in frames.
section: base-attacked#enemies
when_omitted:
  kind: value
  value: ""
  note: With an empty list, the game can crash.
---

Always set three values: for the hard, normal and easy AI, in this order. With fewer, the delay is unpredictable. [Difficulty](/systems/difficulty/) determines which of them an AI player uses.

With `0`, the AI chooses an enemy as soon as it has a building.
