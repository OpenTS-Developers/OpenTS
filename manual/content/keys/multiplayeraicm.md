---
key: MultiplayerAICM
summary: Extra starting credits of the AI in skirmish and multiplayer for each difficulty level, in percent.
section: difficulty#skirmish-and-multiplayer
when_omitted:
  kind: value
  value: ""
  note: "The list is empty, and the game can crash at the start of a match with an AI."
---

With `100,50,0`, the hard AI starts with twice as many credits as without the setting, and the easy AI gets nothing extra. Tiberium that is stored in its silos at the start counts too.

Always set three values, or the game can crash. Countries with [`MultiplayPassive=yes`](/keys/multiplaypassive/) get no extra credits.
