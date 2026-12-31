---
key: FireProne
summary: The frame of the firing animation at which infantry fires while lying down.
section: unit-artwork#infantry-firing
see_also: ["FireUp", "Sequence", "Crawls"]
when_omitted:
  kind: value
  value: "0"
---

If you raise [`FireUp`](/keys/fireup/), set `FireProne` as well: it doesn't use the same value automatically.

It can be at most as high as the number of frames in the `FireProne` animation. With a higher value, the infantry can fire too late, and with a negative one, it never fires while lying down.
