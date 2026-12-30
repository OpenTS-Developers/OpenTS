---
key: Crawls
summary: Determines whether infantry moves slower or faster than normal while it is lying down.
section: capture#fear
see_also: ["Sequence", "Speed"]
when_omitted:
  kind: value
  value: "yes"
---

With `yes`, it moves at two thirds of its normal speed, and with `no`, at one and a half times its normal speed. The same goes for a [cyborg](/keys/cyborg/) that has lost its legs. Jumpjets in flight aren't affected. The animation is always `Crawl` in the [`Sequence`](/keys/sequence/) of the infantry.
