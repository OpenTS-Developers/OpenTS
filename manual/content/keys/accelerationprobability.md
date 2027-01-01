---
key: AccelerationProbability
summary: Chance per frame that a levitating unit without a target or destination starts a thrust in a random direction.
section: locomotors#wandering
see_also: ["MaxVelocityWhenHappy", "AccelerationDuration", "PropulsionSoundEffect"]
when_omitted:
  kind: value
  value: "0.01"
---

With `0`, it doesn't wander. With `.01`, it waits 100 frames on average.
