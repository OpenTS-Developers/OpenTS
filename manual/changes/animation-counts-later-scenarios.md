---
title: Fix animations with End=0 or LoopEnd=0 stopping too early after the first map
category: fix
release: 0.2.0
targets:
- type: key
  id: End
  effect: changed
- type: key
  id: LoopEnd
  effect: changed
credit: [ZivDero]
---

For animations with [`NewTheater=yes`](/keys/newtheater/#scope-animtype) and without [`Theater=yes`](/keys/theater/#scope-animtype), `End=0` means all frames of the SHP file, and `LoopEnd=0` means the value of `End`.

Without `DemandLoad=yes`, this didn't work if the map before had the same theater and the game hadn't been restarted. An animation with [`End=0`](/keys/end/) then ended after its first frame. One that loops with [`LoopEnd=0`](/keys/loopend/) only showed the frame in `LoopStart` in all passes between the first and the last. Now it works on every map.

Of the original animations, only `GAKODK_CD` of the damaged GDI Kodiak was affected, and it looks the same as before.
