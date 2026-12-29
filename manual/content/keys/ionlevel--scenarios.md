---
key: IonLevel
scope: scenarios
label: Maps
summary: How much brighter the map is for each height level during an ion storm. 0.1 adds a tenth of normal daylight.
section: ion-storms#lighting
see_also: [Level, IonGround]
when_omitted:
  kind: context-dependent
  note: The value of `Level` in the same map without its decimals, so normally `0`.
---

If the map sets [`Level`](/keys/level/#scope-scenarios-2), set `IonLevel` to the same value. Without it, high ground is as dark as low ground during the storm.
