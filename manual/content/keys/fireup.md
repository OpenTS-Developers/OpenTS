---
key: FireUp
summary: The frame of the firing animation at which infantry fires while standing.
section: unit-artwork#infantry-firing
see_also: ["FireProne", "Sequence", "JumpJet"]
when_omitted:
  kind: value
  value: "0"
---

It can be at most as high as the number of frames in the `FireUp` animation. With a higher or a negative value, the infantry plays the animation again and again, but normally doesn't fire.

A jumpjet in the air plays the `FireFly` animation instead, but also fires at the frame in `FireUp`. So the value has to fit both animations.
