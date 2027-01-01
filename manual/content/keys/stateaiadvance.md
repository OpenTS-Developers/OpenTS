---
key: StateAIAdvance
summary: The number of game frames for which the particle shows each frame of its image.
section: particle-systems#animation
see_also: ["StartStateAI", "EndStateAI", "Normalized", "DeleteOnStateLimit"]
when_omitted:
  kind: value
  value: "4"
---

About half of the particles play their animation a little slower than that. With `4`, they show each frame for 5 game frames, and the others for 4. So particles that appear together don't stay in step.

Flames with [`Normalized=yes`](/keys/normalized/#scope-particletype) ignore it.

:::danger
Set it to a number from `1` to `127`, or the game can crash when the particle appears.
:::
