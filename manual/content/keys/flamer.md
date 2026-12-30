---
key: Flamer
summary: Makes an animation start one to three fires around itself.
section: destruction-and-debris#fires
see_also: ["Scorch", "SmallFire", "LargeFire"]
when_omitted:
  kind: value
  value: "no"
---

The fires start at the largest frame of the animation: the one with the highest width × height in pixels, without its transparent border. They also appear on water, and on the ground below an animation that plays in the air.

`Flamer=yes` doesn't leave marks on the ground. You can add [`Scorch=yes`](/keys/scorch/) for that. Its single fire is then replaced by the fires of `Flamer`.
