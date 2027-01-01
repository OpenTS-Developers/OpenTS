---
key: AlphaImage
scope: animtype
label: Animations
summary: SHP file that brightens or darkens everything where the animation starts. It stays there when the animation ends.
section: lighting#alpha-images
when_omitted:
  kind: value
  value: ""
---

:::danger
Don't use `AlphaImage` on animations that can end or be removed. The light stays on the map until the mission ends, and a game that is saved after the end of the animation may fail to load.
:::

Each time the animation is created again, it adds another light in its place.
