---
key: IonStormVolume
scope: themes
label: Global setting
summary: Volume of the music while an ion storm plays a sound, from 0 to 1. Values above 1 are percentages.
section: ion-storms#sound-and-music
see_also: [FadeOut, Volume]
when_omitted:
  kind: value
  value: "0.33"
---

The value is a share of the usual volume of the music: `0.5` and `50` are both half as loud. Enter it without `%`, or the default is used.

It has no effect if the ion storm plays a music track instead of a sound, which is the default.
