---
key: BehavesLike
scope: particlesystemtype
label: Particle systems
summary: "How the system creates particles: as smoke, flames, sparks, a railgun trail, gas or a web."
section: particle-systems#particles
see_also: [HoldsWhat, Lifetime, Particle, DamageParticleSystems, AttachedParticleSystem]
when_omitted:
  kind: value
  value: none
  note: "This is a [resetting key](/formats/ini-syntax/#resetting-keys). Repeat it in every rules file or map that has the section of the system, or the system stops working."
---

Always set it, or the system creates no particles.

- `Smoke` moves with the unit or debris that it belongs to. Spark, gas and railgun systems stay where they started, even if the unit that created them moves.
- `Fire` only works on weapons, because it needs a unit or building that fires it.
- `Gas`, `WeakGas` and `Web` create no particles over time. Explosions release them, so set the system as [`Particle`](/keys/particle/) of a warhead.
- `WeakGas` differs from `Gas` in one respect. An explosion releases the particle named in the `WeakGas` system's `HoldsWhat` instead of the one from [`[GasCloudSys]`](/systems/particle-systems/#gas).
