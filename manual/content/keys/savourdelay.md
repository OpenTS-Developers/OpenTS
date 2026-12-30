---
key: SavourDelay
summary: Time between winning or losing and the end of the game, in minutes at 15 fps.
section: mission-settings#mission-end
when_omitted:
  kind: value
  value: ".03"
---

With `0`, the game normally ends immediately, but it still waits a moment if EVA is speaking.

If the player wins a mission but then loses it during this time, the loss counts.

After a player surrenders in multiplayer, the same time passes until all their units and buildings are destroyed.
