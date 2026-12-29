---
key: SuspendDelay
summary: How long the AI's teams are paused after the AI takes their units to defend the base, in minutes at 15 fps.
section: base-attacked#paused-teams
see_also: [SuspendPriority]
when_omitted:
  kind: value
  value: "2"
---

Another attack during this time can start the delay again. With `0`, there is no pause, but the teams still lose their units.

In skirmish and multiplayer, a team that is still empty afterward is removed if it is older than [`DissolveUnfilledTeamDelay`](/keys/dissolveunfilledteamdelay/).
