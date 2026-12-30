---
key: TiberiumHeal
scope: global-rules
label: Global setting
summary: How often units heal on Tiberium, in minutes at 15 fps.
section: tiberium#tiberium-healing
when_omitted:
  kind: value
  value: ".0167"
---

:::danger
Don't set it below `.0012`, or the game crashes as soon as a damaged unit heals on Tiberium.
:::
