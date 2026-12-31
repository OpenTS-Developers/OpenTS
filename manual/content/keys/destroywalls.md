---
key: DestroyWalls
summary: Whether units and buildings of the AI also look for enemy walls to attack.
section: difficulty#repairs-and-walls
when_omitted:
  kind: value
  value: "yes"
  note: "This is a [resetting key](/formats/ini-syntax/#resetting-keys). Repeat it in every rules file or map that has the section of the difficulty level, or it is reset to `yes`."
---

They attack a wall when it is in range and there is no other target closer to them. The warhead of their primary weapon needs [`Wall=yes`](/keys/wall/). They ignore [walls on the map](/systems/walls-and-gates/#walls-on-the-map) that belong to nobody.

Even with `no`, units can attack a wall that blocks their way, or that a script tells them to attack.
