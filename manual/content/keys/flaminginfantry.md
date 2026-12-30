---
key: FlamingInfantry
summary: The animation that replaces infantry when it is killed by a warhead with InfDeath=4.
section: destruction-and-debris#burning-infantry
see_also: [InfDeath, Doggie, IsFlamingGuy, RunningFrames, SmallFire]
when_omitted:
  kind: value
  value: none
---

:::danger
Always set an animation, or the game crashes when infantry dies this way.
:::

The animation is remapped to the color of the player who is watching, not of the infantry's owner. So in multiplayer, each player sees it in a different color.
