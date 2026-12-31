---
key: IonLightningFrequency
summary: Chance that lightning strikes in each frame of an ion storm, in percent.
section: ion-storms#lightning
see_also: [IonLightningRandomness]
when_omitted:
  kind: value
  value: "25"
---

Enter the number without `%`: with `25%`, there is almost no lightning.

The number can have one decimal place, such as `0.5`. But if a later rules file or the map has a `[General]` section without this key, the number is rounded down there, and `0.5` becomes `0`. Repeat the key in that file.
