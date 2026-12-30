---
key: Scatter
scope: mission-behavior
label: Missions
summary: "Allows units on this mission to move away when they are hit and don't return fire."
section: target-selection#unit-missions
see_also: [Paralyzed, Zombie, PlayerScatter]
when_omitted:
  kind: value
  value: "yes"
---

The player's units normally only do this with [`PlayerScatter=yes`](/keys/playerscatter/) or the `SCATTER` ability.

With `no`, infantry and vehicles that stand still can still move out of the way of vehicles, air strikes and grenades. The player's Scatter hotkey also works on them, but not on aircraft.

Vehicles on `Sleep`, `Sticky` and `Unload` never scatter, even with `Scatter=yes`.
