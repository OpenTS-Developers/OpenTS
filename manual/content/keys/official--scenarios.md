---
key: Official
scope: scenarios
label: Start positions
summary: With yes, starting positions after a gap in the numbers normally aren't used.
section: starting-forces#starting-positions
when_omitted:
  kind: value
  value: "no"
---

A position after a gap is only used if its number is lower than the number of players, including the AI. If the map has the positions `0`, `1`, `2` and `5`, four players can't use `5`, and one of them starts on open ground.

This doesn't apply if a client lets somebody choose a position. Then all positions on the map can be used.
