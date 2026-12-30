---
key: TiberiumExplosive
scope: global-rules
label: Global setting
summary: Makes vehicles that carry Tiberium cause an extra explosion when they are destroyed.
section: tiberium#harvester-explosions
see_also: ["Power", "Storage"]
when_omitted:
  kind: value
  value: "no"
---

It also applies to vehicles that carry veins. Their explosion uses the [`Power`](/keys/power/#scope-tiberium) of the first type in `[Tiberiums]`.
