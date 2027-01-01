---
key: MinZVelocity
summary: Lowest upward speed of sparks, in leptons per frame.
section: particle-systems#speed
see_also: ["ZVelocityRange", "XVelocity", "YVelocity", "BehavesLike"]
when_omitted:
  kind: value
  value: "0"
---

With a higher value, the sparks fly higher and it takes longer until they land. [`Gravity`](/keys/gravity/) pulls them down. With a negative number, they can start downward.
