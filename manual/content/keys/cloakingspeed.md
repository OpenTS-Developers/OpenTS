---
key: CloakingSpeed
summary: How fast a unit fades when it cloaks or uncloaks, in frames per stage.
section: cloaking#cloaking
see_also: [CloakingStages]
when_omitted:
  kind: value
  value: "7"
---

The number of stages is [`CloakingStages`](/keys/cloakingstages/):

```text
frames to cloak   = CloakingSpeed × (CloakingStages / 2, rounded up)
frames to uncloak = CloakingSpeed × (CloakingStages − 1)
```

Before a unit can fire a weapon with [`DecloakToFire=yes`](/keys/decloaktofire/), the default, it has to uncloak completely. So a higher value also delays its first shot. Aircraft don't wait.

Don't set it to `0`: the unit then gets stuck while it uncloaks, and usually can't fire or cloak again. Negative values work like `1`.

Buildings always take 15 frames to cloak and 15 to uncloak, regardless of this key.
