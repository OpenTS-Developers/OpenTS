---
key: LaserFencePost
summary: Makes a building a post that connects to other posts with a laser fence.
section: walls-and-gates#laser-fences
when_omitted:
  kind: value
  value: "no"
---

Without a [`GuardRange`](/keys/guardrange/), the post never gets a fence. The value is rounded down to whole cells and includes the cell of the other post, so with `10`, up to 9 sections fit in between.

If posts have different values, parts of a fence can remain on the map when one of its posts is gone, or not switch on and off with the rest.
