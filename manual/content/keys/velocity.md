---
key: Velocity
summary: Speed of smoke, flames and railgun trails, in leptons per frame.
section: [particle-systems#smoke, particle-systems#flames]
see_also: ["Deacc", "BehavesLike", "XVelocity", "MinZVelocity"]
when_omitted:
  kind: value
  value: "0"
---

A cell is 256 leptons wide. What the speed does depends on the `BehavesLike` of the particle:

- **`Smoke`** rises at this speed. Each puff is up to 1 lepton per frame faster or slower, but normally not slower than `2`.
- **`Fire`** flies toward the target, at 90% of this speed on average. Without a `Velocity`, flames disappear immediately.
- **`Railgun`** particles move away from the beam, so the trail gets wider. Because they do so in every frame, values below `1` are usually enough.

Other particles ignore it. For sparks, set [`XVelocity`](/keys/xvelocity/), [`YVelocity`](/keys/yvelocity/) and [`MinZVelocity`](/keys/minzvelocity/) instead.
