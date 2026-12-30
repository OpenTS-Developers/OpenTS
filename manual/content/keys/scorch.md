---
key: Scorch
summary: Makes the animation leave a scorch mark on the ground and start a small fire.
section: terrain#craters-from-animations
see_also: ["Crater", "Flamer", "Scorches", "SmallFire"]
when_omitted:
  kind: value
  value: "no"
---

Both happen each time the animation reaches its largest frame: the one with the highest width × height in pixels, without its transparent border. If this is the frame in [`Start`](/keys/start/), and `Start` is above `0`, the animation normally leaves no mark and no fire.

The fire is the animation in [`SmallFire`](/keys/smallfire/). Always set one, or the game crashes. The fire can appear even if no scorch mark fits, but only if the animation plays less than 10 leptons above the ground. No fire appears on water, beaches, ice or rock. With [`Flamer=yes`](/keys/flamer/), the fires of `Flamer` replace it.

On [debris](/systems/debris/) and [meteors](/systems/debris/#meteors), it leaves no mark where they land. Set `Scorch=yes` on their [`ExpireAnim`](/keys/expireanim/) instead.
