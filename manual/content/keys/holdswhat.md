---
key: HoldsWhat
summary: The particle that the system creates.
section: particle-systems#particles
see_also: [BehavesLike, NextParticle, Particle]
when_omitted:
  kind: value
  value: ""
  note: "This is a [resetting key](/formats/ini-syntax/#resetting-keys). Repeat it in every rules file or map that has the section of the system, or the effect becomes invisible or crashes the game."
---

If the system on a warhead has `BehavesLike=Gas`, the explosion always releases the particle in the `HoldsWhat` of [`[GasCloudSys]`](/systems/particle-systems/#gas).
