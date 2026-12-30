---
key: LeptonsPerSightIncrease
summary: How much height lets units and buildings see 10% farther, in leptons.
section: map-visibility#height
see_also: [Sight, VeteranSight, EliteSight]
when_omitted:
  kind: value
  value: "50"
---

:::danger
Don't set it to `0`, or the game crashes as soon as a unit or building is placed on the map.
:::

To turn the bonus off, set a value above any height that your units get to, such as `10000`.

```text
steps = height / LeptonsPerSightIncrease, rounded down
cells = Sight × (1 + 0.1 × steps), rounded down
```

One height level is 104 leptons. Because the result is rounded down, units with a low [`Sight`](/keys/sight/) may not see farther on a small hill.
