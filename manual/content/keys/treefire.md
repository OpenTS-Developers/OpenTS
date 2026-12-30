---
key: TreeFire
summary: Two fires for burning trees and other terrain objects.
section: destruction-and-debris#burning-trees
see_also: [Sparky, Wood, Immune, TreeFlammability, OnFire]
when_omitted:
  kind: value
  value: ""
---

Set two animations. With only one, it is always used, and without any, trees don't catch fire. If you list more than two, the others are ignored.

Give both [`LoopCount=1`](/keys/loopcount/), and the tree burns until it is destroyed. With `0` or `-1`, the fire normally goes out after the animation has played once, and the tree can catch fire again.
