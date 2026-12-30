---
key: Translucency
scope: particletype
label: Particles
summary: How translucent the particle is, in percent. Only 25, 50 and 75 work.
section: particle-systems#animation
see_also: ["Translucent25State", "Translucent50State", "BehavesLike"]
when_omitted:
  kind: value
  value: "0"
---

With values in between, such as `30` or `60`, the particle isn't translucent.

If smoke turns into a [`NextParticle`](/keys/nextparticle/), the `Translucency` of the new particle is ignored. It starts with the translucency of the old one, usually increased by 25.
