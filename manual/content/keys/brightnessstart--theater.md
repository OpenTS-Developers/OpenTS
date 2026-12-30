---
key: BrightnessStart
scope: theater
label: Theaters
summary: Makes the ground brighter or darker on the radar.
section: theaters#radar-brightness
see_also: [BrightnessEnd]
when_omitted:
  kind: context-dependent
  note: "`0.8` for `SNOW`, `1.0` for all others."
---

`1.0` uses the colors from the tile files. On higher ground, [`BrightnessEnd`](/keys/brightnessend/) changes them too.
