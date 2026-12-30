---
key: IonGround
scope: scenarios
label: Maps
summary: How much darker the whole map is during an ion storm. 0.1 takes away a tenth of normal daylight.
section: ion-storms#lighting
see_also: [Ground, IonLevel]
when_omitted:
  kind: context-dependent
  note: The value of `Ground` in the same map without its decimals, so normally `0`.
---

If the map sets [`Ground`](/keys/ground/), set `IonGround` to the same value. Otherwise the map normally gets brighter when the storm starts.
