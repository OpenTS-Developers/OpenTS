---
key: IonLightningRandomness
summary: How much of the lightning in an ion storm strikes random cells instead of units and buildings, in percent.
section: ion-storms#lightning
see_also: [IonLightningFrequency, IonImmune, LightningRod]
when_omitted:
  kind: value
  value: "75"
---

With `100`, all lightning strikes random cells, and [`LightningRod`](/keys/lightningrod/) has no effect. Some of these cells are outside the playable area. With `0`, all lightning is aimed at units and buildings.

With a low value, there is less lightning on a map with few units and buildings, because the game doesn't always find a target.
