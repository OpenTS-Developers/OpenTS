---
key: Edge
summary: Edge of the map where reinforcements without a waypoint arrive in a mission.
section: mission-settings#mission-houses
see_also: [PlayerControl, Credits]
when_omitted:
  kind: value
  value: North
---

Infantry and vehicles enter at a random free place on this edge of the [playable area](/keys/localsize/). If the TeamType has a [`Waypoint`](/keys/waypoint/), `Edge` only sets the direction that the units face when they arrive.

It has no effect on drop pods, tunneling units, infantry that comes out of a building or vehicle at the waypoint, and the action [Reinforcement (team) [at waypoint]...](/mapping/actions/taction-reinforcements-special/).

Units that retreat don't use it either: they go to the nearest edge.
