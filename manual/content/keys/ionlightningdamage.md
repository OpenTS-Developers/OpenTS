---
key: IonLightningDamage
summary: Damage of each lightning strike in an ion storm.
section: ion-storms#lightning
see_also: [IonStormWarhead]
when_omitted:
  kind: value
  value: "500"
---

:::danger
With `0`, the game crashes when lightning strikes. For an ion storm without lightning, set [`IonLightningFrequency=0`](/keys/ionlightningfrequency/).
:::

The damage normally also determines which [explosion animation](/systems/warheads/#explosion-animations) of the warhead is used.
