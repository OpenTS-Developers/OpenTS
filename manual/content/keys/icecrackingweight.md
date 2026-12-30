---
key: IceCrackingWeight
summary: The lowest Weight with which a vehicle cracks the ice that it drives onto.
section: terrain#ice
see_also: [IceBreakingWeight, Weight, IceCrackSounds, IceSolidifyFrameTime]
when_omitted:
  kind: value
  value: "2"
---

Set it below [`IceBreakingWeight`](/keys/icebreakingweight/). Otherwise vehicles never crack ice: it breaks immediately or isn't damaged.
