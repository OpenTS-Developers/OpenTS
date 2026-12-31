---
key: IceSolidifyFrameTime
summary: Time until cracked ice freezes again, in frames.
section: terrain#ice-growth
see_also: [IceGrowthRate, IceGrowthEnabled, IceCrackingWeight, IceBreakingWeight, IceCrackSounds]
when_omitted:
  kind: value
  value: "500"
---

Until then, vehicles that would only crack the ice break through it. With `0`, the ice freezes again in the next frame.

When a cell freezes, the cracked cells directly beside it freeze too, even if they cracked later.
