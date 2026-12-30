---
key: Acceleration
scope: levitation-controls
label: Levitating units
summary: Speed that a levitating unit gains in each frame of a thrust, in leptons per frame.
section: locomotors#thrust
see_also: ["AccelerationDuration", "InitialBoost", "Drag", "AccelerationProbability"]
when_omitted:
  kind: value
  value: "0.5"
---

With `0`, a thrust consists only of the [`InitialBoost`](/keys/initialboost/).

:::danger
The game freezes when a levitating unit moves more than a cell in one frame, so keep its speed well below 256 leptons per frame.
:::
