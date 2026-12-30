---
title: Fix heavy vehicles sinking in open water, and amphibious ones when they break ice
category: fix
release: 0.3.0
targets:
- type: key
  id: IceBreakingWeight
  effect: changed
credit: [ZivDero]
---

Vehicles with a `Weight` of [`IceBreakingWeight`](/keys/icebreakingweight/) or more also broke cells without any ice. They sank in open water, and the water around them turned into the edges of ice. Now something only breaks where there is ice, and heavy vehicles that can enter water drive through it unharmed.

A vehicle that broke the ice also sank if it could swim, although other vehicles that could swim didn't sink there. Now no vehicle sinks when ice breaks if its [`MovementZone`](/reference/enums/movement-zone/) is `Amphibious`, `AmphibiousCrusher`, `AmphibiousDestroyer`, `Water` or `WaterBeach`.
