---
key: BehavesLike
scope: particletype
label: Particles
summary: How the particle moves and whether it does damage.
section: particle-systems#particles
see_also: ["MaxEC", "NextParticle", "Velocity", "WindEffect", "Warhead"]
when_omitted:
  kind: value
  value: none
  note: "This is a [resetting key](/formats/ini-syntax/#resetting-keys). Repeat it in every rules file or map that has the section of the particle, or the particle no longer moves or does damage."
---

| Value | What the particle does |
| --- | --- |
| `Smoke` | Rises and drifts a little to the sides. It disappears below bridges. |
| `Gas` | Sinks to the ground, spreads out there and does damage. Buildings and walls don't stop it. |
| `WeakGas` | Moves like `Gas`, but does no damage, even with `Damage` and `Warhead`. |
| `Fire` | Flies in a straight line and does damage. It disappears where the ground rises. |
| `Spark` | Flies in an arc and disappears when it hits the ground or a building. It does no damage. |
| `Railgun` | Moves away from the beam if it has a [`Velocity`](/keys/velocity/). It does no damage. |
| `Web` | Doesn't move. If its [`Warhead`](/keys/warhead/#scope-particletype) has [`Webby=yes`](/keys/webby/), it also catches infantry that enters its cell later. |

Without a `BehavesLike`, the particle doesn't move and only shows the first frame of its image.
