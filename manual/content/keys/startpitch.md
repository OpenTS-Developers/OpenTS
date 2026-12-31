---
key: StartPitch
summary: Angle that the barrel turns back to when the building undeploys, in eighths of a turn.
section: deploying#turret-and-barrel
see_also: [StartFacing, IsJuggernaut, Artillary, TickTank, UndeploysInto]
when_omitted:
  kind: value
  value: "2"
---

`2` is level, and `1` points 45 degrees up.

It only works for buildings with [`IsJuggernaut=yes`](/keys/isjuggernaut/) or [`Artillary=yes`](/keys/artillary/). The barrel is always level when the building is placed, regardless of this setting.
